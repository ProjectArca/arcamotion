/* Standalone Skia C++ Plugin for ArcaMotion (`libarca_skia.{dylib,so}`).
 * Implements `ArcaSkiaApi` (ARCA_SKIA_ABI_VERSION = 1) with:
 *   - CPU raster backend (`SkSurfaces::Raster`)
 *   - GPU Ganesh backend (Metal on macOS, surfaceless EGL/GLESv3 on Linux)
 *   - SVG path parsing, arbitrary path clipping, stroke caps/joins/dashes
 *   - Linear, radial, and conic/sweep gradients
 *   - SkPathOps boolean operations (difference, intersect, union, xor, reverse-diff)
 *   - SkImageFilters blur / color matrix / drop shadow
 *   - SkSL RuntimeEffect shaders
 *   - SkFontMgr + HarfBuzz/ICU text shaping & color emoji (via SkParagraph when headers present)
 *
 * Build via `skia-backend/build.sh` against prebuilt `JetBrains/skia-pack` (`m144-e2e6623374-4`).
 */
#include "../pkg/raster/csrc/arca_skia.h"
#include "../pkg/raster/csrc/arca_raster.h"

#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "include/core/SkAlphaType.h"
#include "include/core/SkBitmap.h"
#include "include/core/SkBlendMode.h"
#include "include/core/SkBlurTypes.h"
#include "include/core/SkCanvas.h"
#include "include/core/SkClipOp.h"
#include "include/core/SkColor.h"
#include "include/core/SkColorFilter.h"
#include "include/core/SkColorSpace.h"
#include "include/core/SkColorType.h"
#include "include/core/SkData.h"
#include "include/core/SkFont.h"
#include "include/core/SkFontMgr.h"
#include "include/core/SkFontMetrics.h"
#include "include/core/SkFontStyle.h"
#include "include/core/SkImage.h"
#include "include/core/SkImageFilter.h"
#include "include/core/SkImageInfo.h"
#include "include/core/SkMaskFilter.h"
#include "include/core/SkMatrix.h"
#include "include/core/SkPaint.h"
#include "include/core/SkPath.h"
#include "include/core/SkPathEffect.h"
#include "include/core/SkPixmap.h"
#include "include/core/SkRRect.h"
#include "include/core/SkRect.h"
#include "include/core/SkSamplingOptions.h"
#include "include/core/SkShader.h"
#include "include/core/SkStream.h"
#include "include/core/SkString.h"
#include "include/core/SkSurface.h"
#include "include/core/SkTypeface.h"
#include "include/effects/SkColorMatrix.h"
#include "include/effects/SkDashPathEffect.h"
#include "include/effects/SkGradientShader.h"
#include "include/effects/SkImageFilters.h"
#include "include/effects/SkRuntimeEffect.h"
#include "include/pathops/SkPathOps.h"
#include "include/utils/SkParsePath.h"

#if __has_include("include/gpu/ganesh/GrDirectContext.h") && __has_include("include/gpu/ganesh/SkSurfaceGanesh.h")
#define ARCA_SKIA_HAS_GANESH 1
#include "include/gpu/ganesh/GrBackendSurface.h"
#include "include/gpu/ganesh/GrDirectContext.h"
#include "include/gpu/ganesh/SkSurfaceGanesh.h"
#else
#define ARCA_SKIA_HAS_GANESH 0
#endif

#if ARCA_SKIA_HAS_GANESH && defined(__APPLE__) && defined(__OBJC__)
#import <Metal/Metal.h>
#include "include/gpu/ganesh/mtl/GrMtlBackendContext.h"
#include "include/gpu/ganesh/mtl/GrMtlDirectContext.h"
#define ARCA_SKIA_HAS_METAL 1
#else
#define ARCA_SKIA_HAS_METAL 0
#endif

#if ARCA_SKIA_HAS_GANESH && defined(__linux__)
#include <dlfcn.h>
#include "include/gpu/ganesh/gl/GrGLDirectContext.h"
#include "include/gpu/ganesh/gl/GrGLInterface.h"
#define ARCA_SKIA_HAS_EGL_GL 1
#else
#define ARCA_SKIA_HAS_EGL_GL 0
#endif

#if __has_include("include/ports/SkFontMgr_mac_ct.h") && defined(__APPLE__)
#include "include/ports/SkFontMgr_mac_ct.h"
#define ARCA_FONTMGR_CT 1
#else
#define ARCA_FONTMGR_CT 0
#endif

#if __has_include("include/ports/SkFontMgr_fontconfig.h") && __has_include("include/ports/SkFontScanner_FreeType.h") && defined(__linux__)
#include "include/ports/SkFontMgr_fontconfig.h"
#include "include/ports/SkFontScanner_FreeType.h"
#define ARCA_FONTMGR_FC 1
#else
#define ARCA_FONTMGR_FC 0
#endif

#if __has_include("modules/skparagraph/include/ParagraphBuilder.h")
#include "modules/skparagraph/include/FontCollection.h"
#include "modules/skparagraph/include/Paragraph.h"
#include "modules/skparagraph/include/ParagraphBuilder.h"
#include "modules/skparagraph/include/ParagraphStyle.h"
#include "modules/skparagraph/include/TextStyle.h"
#define ARCA_SKIA_HAS_PARAGRAPH 1
#else
#define ARCA_SKIA_HAS_PARAGRAPH 0
#endif

namespace {

constexpr double kPi = 3.14159265358979323846;

struct SurfState {
    double alpha = 1.0;
    int blend_mode = ARCA_BLEND_NORMAL;
};

struct SurfSlot {
    sk_sp<SkSurface> surface;
    int w = 0;
    int h = 0;
    bool is_gpu = false;
    SurfState state;
    std::vector<SurfState> stack;
};

struct CustomFont {
    std::string family;
    int weight = 400;
    sk_sp<SkTypeface> typeface;
};

static std::unordered_map<int64_t, std::unique_ptr<SurfSlot>> g_surfs;
static int64_t g_next_h = 1;
static std::vector<CustomFont> g_fonts;
static sk_sp<SkFontMgr> g_font_mgr;
static std::string g_info_cpu;
static std::string g_info_gpu;

#if ARCA_SKIA_HAS_GANESH
static sk_sp<GrDirectContext> g_gpu_ctx;
static bool g_gpu_init_tried = false;
#endif

#if ARCA_SKIA_HAS_METAL
static id<MTLDevice> g_mtl_device = nil;
static id<MTLCommandQueue> g_mtl_queue = nil;
#endif

#if ARCA_SKIA_HAS_EGL_GL
typedef void *ArcaEGLDisplay;
typedef void *ArcaEGLContext;
typedef void *ArcaEGLSurface;
typedef void *ArcaEGLConfig;
typedef int32_t ArcaEGLint;
typedef unsigned int ArcaEGLBoolean;
static void *g_egl_lib = nullptr;
static ArcaEGLDisplay g_egl_dpy = nullptr;
static ArcaEGLContext g_egl_ctx = nullptr;
static ArcaEGLSurface g_egl_surf = nullptr;
#endif

static sk_sp<SkFontMgr> get_font_mgr() {
    if (g_font_mgr) return g_font_mgr;
#if ARCA_FONTMGR_CT
    g_font_mgr = SkFontMgr_New_CoreText(nullptr);
#elif ARCA_FONTMGR_FC
    g_font_mgr = SkFontMgr_New_FontConfig(nullptr, SkFontScanner_Make_FreeType());
#else
    g_font_mgr = SkFontMgr::RefEmpty();
#endif
    return g_font_mgr;
}

static bool ensure_gpu_context() {
#if !ARCA_SKIA_HAS_GANESH
    return false;
#else
    if (g_gpu_ctx) return true;
    if (g_gpu_init_tried) return false;
    g_gpu_init_tried = true;

#if ARCA_SKIA_HAS_METAL
    @autoreleasepool {
        g_mtl_device = MTLCreateSystemDefaultDevice();
        if (!g_mtl_device) return false;
        g_mtl_queue = [g_mtl_device newCommandQueue];
        if (!g_mtl_queue) return false;
        GrMtlBackendContext bc;
        bc.fDevice.retain((__bridge const void *)g_mtl_device);
        bc.fQueue.retain((__bridge const void *)g_mtl_queue);
        g_gpu_ctx = GrDirectContexts::MakeMetal(bc);
        return g_gpu_ctx != nullptr;
    }
#elif ARCA_SKIA_HAS_EGL_GL
    g_egl_lib = dlopen("libEGL.so.1", RTLD_LAZY | RTLD_GLOBAL);
    if (!g_egl_lib) g_egl_lib = dlopen("libEGL.so", RTLD_LAZY | RTLD_GLOBAL);
    if (!g_egl_lib) return false;
    void *gles = dlopen("libGLESv2.so.2", RTLD_LAZY | RTLD_GLOBAL);
    if (!gles) gles = dlopen("libGLESv2.so", RTLD_LAZY | RTLD_GLOBAL);
    (void)gles;

    auto eglGetDisplay = (ArcaEGLDisplay (*)(void *))dlsym(g_egl_lib, "eglGetDisplay");
    auto eglInitialize = (ArcaEGLBoolean (*)(ArcaEGLDisplay, ArcaEGLint *, ArcaEGLint *))dlsym(g_egl_lib, "eglInitialize");
    auto eglBindAPI = (ArcaEGLBoolean (*)(unsigned int))dlsym(g_egl_lib, "eglBindAPI");
    auto eglChooseConfig = (ArcaEGLBoolean (*)(ArcaEGLDisplay, const ArcaEGLint *, ArcaEGLConfig *, ArcaEGLint, ArcaEGLint *))dlsym(g_egl_lib, "eglChooseConfig");
    auto eglCreatePbufferSurface = (ArcaEGLSurface (*)(ArcaEGLDisplay, ArcaEGLConfig, const ArcaEGLint *))dlsym(g_egl_lib, "eglCreatePbufferSurface");
    auto eglCreateContext = (ArcaEGLContext (*)(ArcaEGLDisplay, ArcaEGLConfig, ArcaEGLContext, const ArcaEGLint *))dlsym(g_egl_lib, "eglCreateContext");
    auto eglMakeCurrent = (ArcaEGLBoolean (*)(ArcaEGLDisplay, ArcaEGLSurface, ArcaEGLSurface, ArcaEGLContext))dlsym(g_egl_lib, "eglMakeCurrent");
    if (!eglGetDisplay || !eglInitialize || !eglBindAPI || !eglChooseConfig || !eglCreatePbufferSurface || !eglCreateContext || !eglMakeCurrent) {
        return false;
    }

    g_egl_dpy = eglGetDisplay(nullptr);
    if (!g_egl_dpy) return false;
    ArcaEGLint maj = 0, min = 0;
    if (!eglInitialize(g_egl_dpy, &maj, &min)) return false;
    eglBindAPI(0x30A0 /* EGL_OPENGL_ES_API */);
    const ArcaEGLint cfg_attrs[] = {
        0x3033, 0x0001, /* EGL_SURFACE_TYPE, EGL_PBUFFER_BIT */
        0x3040, 0x0040, /* EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT */
        0x3024, 8, 0x3023, 8, 0x3022, 8, 0x3021, 8,
        0x3038 /* EGL_NONE */
    };
    ArcaEGLConfig cfg = nullptr;
    ArcaEGLint ncfg = 0;
    if (!eglChooseConfig(g_egl_dpy, cfg_attrs, &cfg, 1, &ncfg) || ncfg == 0) return false;
    const ArcaEGLint pb_attrs[] = { 0x3057, 1, 0x3056, 1, 0x3038 };
    g_egl_surf = eglCreatePbufferSurface(g_egl_dpy, cfg, pb_attrs);
    const ArcaEGLint ctx_attrs[] = { 0x3098, 3, 0x3038 /* EGL_CONTEXT_CLIENT_VERSION, 3 */ };
    g_egl_ctx = eglCreateContext(g_egl_dpy, cfg, nullptr, ctx_attrs);
    if (!g_egl_surf || !g_egl_ctx) return false;
    if (!eglMakeCurrent(g_egl_dpy, g_egl_surf, g_egl_surf, g_egl_ctx)) return false;

    sk_sp<const GrGLInterface> iface = GrGLMakeNativeInterface();
    if (!iface) return false;
    g_gpu_ctx = GrDirectContexts::MakeGL(iface);
    return g_gpu_ctx != nullptr;
#else
    return false;
#endif
#endif
}

static SurfSlot *get_slot(int64_t h) {
    auto it = g_surfs.find(h);
    return (it == g_surfs.end()) ? nullptr : it->second.get();
}

static SkColor to_sk_color(int64_t rgba, double alpha_mul = 1.0) {
    uint8_t r = static_cast<uint8_t>((rgba >> 24) & 0xFF);
    uint8_t g = static_cast<uint8_t>((rgba >> 16) & 0xFF);
    uint8_t b = static_cast<uint8_t>((rgba >> 8) & 0xFF);
    uint8_t a = static_cast<uint8_t>(rgba & 0xFF);
    int ea = static_cast<int>(std::lround(static_cast<double>(a) * std::clamp(alpha_mul, 0.0, 1.0)));
    return SkColorSetARGB(std::clamp(ea, 0, 255), r, g, b);
}

static SkBlendMode to_sk_blend(int mode) {
    switch (mode) {
    case ARCA_BLEND_MULTIPLY:   return SkBlendMode::kMultiply;
    case ARCA_BLEND_SCREEN:     return SkBlendMode::kScreen;
    case ARCA_BLEND_OVERLAY:    return SkBlendMode::kOverlay;
    case ARCA_BLEND_DARKEN:     return SkBlendMode::kDarken;
    case ARCA_BLEND_LIGHTEN:    return SkBlendMode::kLighten;
    case ARCA_BLEND_ADD:        return SkBlendMode::kPlus;
    case ARCA_BLEND_DIFFERENCE: return SkBlendMode::kDifference;
    default:                    return SkBlendMode::kSrcOver;
    }
}

static SkPaint make_paint(SurfSlot *s, int64_t rgba) {
    SkPaint p;
    p.setAntiAlias(true);
    p.setColor(to_sk_color(rgba, s->state.alpha));
    p.setBlendMode(to_sk_blend(s->state.blend_mode));
    return p;
}

static std::string clean_family(const char *in) {
    if (!in) return "sans-serif";
    while (*in == ' ' || *in == '\'' || *in == '"') ++in;
    std::string out;
    while (*in && *in != ',' && *in != '\'' && *in != '"') {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(*in++))));
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    return out.empty() ? "sans-serif" : out;
}

struct ParsedStops {
    std::vector<SkColor> colors;
    std::vector<SkScalar> pos;
};

static ParsedStops parse_stops(const char *s, double alpha_mul) {
    ParsedStops out;
    if (!s || !s[0]) return out;
    const char *p = s;
    while (*p) {
        while (*p == ';' || *p == '|' || *p == ',' || *p == ' ') ++p;
        if (!*p) break;
        char *end = nullptr;
        double pos = std::strtod(p, &end);
        if (end == p) break;
        p = end;
        if (*p == ':') ++p;
        if (*p == '#') ++p;
        else if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;
        uint64_t col = std::strtoull(p, &end, 16);
        size_t digits = static_cast<size_t>(end - p);
        p = end;
        uint8_t r, g, b, a = 255;
        if (digits <= 6) {
            r = static_cast<uint8_t>((col >> 16) & 0xFF);
            g = static_cast<uint8_t>((col >> 8) & 0xFF);
            b = static_cast<uint8_t>(col & 0xFF);
        } else {
            r = static_cast<uint8_t>((col >> 24) & 0xFF);
            g = static_cast<uint8_t>((col >> 16) & 0xFF);
            b = static_cast<uint8_t>((col >> 8) & 0xFF);
            a = static_cast<uint8_t>(col & 0xFF);
        }
        int ea = std::clamp(static_cast<int>(std::lround(a * std::clamp(alpha_mul, 0.0, 1.0))), 0, 255);
        out.colors.push_back(SkColorSetARGB(ea, r, g, b));
        out.pos.push_back(static_cast<SkScalar>(std::clamp(pos, 0.0, 1.0)));
        while (*p && *p != ';' && *p != '|' && *p != ',') ++p;
    }
    return out;
}

static sk_sp<SkTypeface> resolve_typeface(const char *family, int weight) {
    std::string fam = clean_family(family);
    int w = weight > 0 ? weight : 400;

    int best_idx = -1, best_diff = 99999;
    for (size_t i = 0; i < g_fonts.size(); ++i) {
        if (g_fonts[i].family == fam) {
            int diff = std::abs(g_fonts[i].weight - w);
            if (diff < best_diff) {
                best_diff = diff;
                best_idx = static_cast<int>(i);
            }
        }
    }
    if (best_idx >= 0) return g_fonts[best_idx].typeface;

    sk_sp<SkFontMgr> fm = get_font_mgr();
    SkFontStyle style(w, SkFontStyle::kNormal_Width, SkFontStyle::kUpright_Slant);
    const char *fallback = "Helvetica Neue";
    if (fam.find("mono") != std::string::npos || fam.find("code") != std::string::npos || fam.find("courier") != std::string::npos) {
#ifdef __APPLE__
        fallback = "Menlo";
#else
        fallback = "DejaVu Sans Mono";
#endif
    } else if (fam.find("serif") != std::string::npos && fam.find("sans") == std::string::npos) {
        fallback = "Georgia";
    } else {
#ifndef __APPLE__
        fallback = "DejaVu Sans";
#endif
    }
    sk_sp<SkTypeface> tf = fm->matchFamilyStyle(fam.c_str(), style);
    if (!tf) tf = fm->matchFamilyStyle(fallback, style);
    if (!tf) tf = fm->matchFamilyStyle(nullptr, style);
    if (!tf) tf = fm->legacyMakeTypeface(nullptr, style);
    return tf;
}

static void draw_rrect_or_rect(SkCanvas *c, double x, double y, double w, double h, double r, const SkPaint &p) {
    SkRect rect = SkRect::MakeXYWH(static_cast<SkScalar>(x), static_cast<SkScalar>(y),
                                   static_cast<SkScalar>(w), static_cast<SkScalar>(h));
    if (r > 0.5) {
        double rr = std::min(r, std::min(w, h) * 0.5);
        c->drawRRect(SkRRect::MakeRectXY(rect, static_cast<SkScalar>(rr), static_cast<SkScalar>(rr)), p);
    } else {
        c->drawRect(rect, p);
    }
}

/* ---- ABI Implementations ---- */

static const char *sk_backend_info(int use_gpu) {
    if (use_gpu && ensure_gpu_context()) {
#if ARCA_SKIA_HAS_METAL
        g_info_gpu = ARCA_SKIA_HAS_PARAGRAPH
            ? "Skia m144 (Ganesh Metal GPU + SkParagraph)"
            : "Skia m144 (Ganesh Metal GPU)";
#elif ARCA_SKIA_HAS_EGL_GL
        g_info_gpu = ARCA_SKIA_HAS_PARAGRAPH
            ? "Skia m144 (Ganesh EGL/GLESv3 GPU + SkParagraph)"
            : "Skia m144 (Ganesh EGL/GLESv3 GPU)";
#else
        g_info_gpu = "Skia m144 (CPU Raster fallback)";
#endif
        return g_info_gpu.c_str();
    }
    g_info_cpu = ARCA_SKIA_HAS_PARAGRAPH
        ? "Skia m144 (CPU Raster + SkParagraph)"
        : "Skia m144 (CPU Raster)";
    return g_info_cpu.c_str();
}

static int64_t sk_create(int w, int h, int use_gpu) {
    if (w <= 0 || h <= 0) return 0;
    SkImageInfo info = SkImageInfo::Make(w, h, kRGBA_8888_SkColorType, kPremul_SkAlphaType);
    sk_sp<SkSurface> surf;
    bool got_gpu = false;
#if ARCA_SKIA_HAS_GANESH
    if (use_gpu && ensure_gpu_context()) {
        surf = SkSurfaces::RenderTarget(g_gpu_ctx.get(), skgpu::Budgeted::kNo, info);
        got_gpu = (surf != nullptr);
    }
#endif
    if (!surf) {
        surf = SkSurfaces::Raster(info);
    }
    if (!surf) return 0;
    surf->getCanvas()->clear(SK_ColorTRANSPARENT);
    auto slot = std::make_unique<SurfSlot>();
    slot->surface = std::move(surf);
    slot->w = w;
    slot->h = h;
    slot->is_gpu = got_gpu;
    int64_t id = g_next_h++;
    g_surfs[id] = std::move(slot);
    return id;
}

static void sk_destroy(int64_t sk_h) {
    g_surfs.erase(sk_h);
}

static int sk_read_pixels_rgba(int64_t sk_h, uint8_t *dst_rgba, int w, int h) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !dst_rgba || !s->surface) return 0;
#if ARCA_SKIA_HAS_GANESH
    if (s->is_gpu && g_gpu_ctx) {
        g_gpu_ctx->flushAndSubmit(s->surface.get());
    }
#endif
    SkImageInfo dst_info = SkImageInfo::Make(w, h, kRGBA_8888_SkColorType, kUnpremul_SkAlphaType);
    return s->surface->readPixels(dst_info, dst_rgba, static_cast<size_t>(w) * 4, 0, 0) ? 1 : 0;
}

static int sk_write_pixels_rgba(int64_t sk_h, const uint8_t *src_rgba, int w, int h) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !src_rgba || !s->surface) return 0;
    /* writePixels bypasses SkCanvas matrix, clip, alpha, and blend state completely. */
    SkImageInfo src_info = SkImageInfo::Make(w, h, kRGBA_8888_SkColorType, kUnpremul_SkAlphaType);
    SkPixmap pm(src_info, src_rgba, static_cast<size_t>(w) * 4);
    s->surface->writePixels(pm, 0, 0);
    return 1;
}

static void sk_clear(int64_t sk_h, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s) return;
    s->surface->getCanvas()->clear(to_sk_color(rgba, 1.0));
}

static void sk_save(int64_t sk_h) {
    SurfSlot *s = get_slot(sk_h);
    if (!s) return;
    s->stack.push_back(s->state);
    s->surface->getCanvas()->save();
}

static void sk_restore(int64_t sk_h) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || s->stack.empty()) return;
    s->state = s->stack.back();
    s->stack.pop_back();
    s->surface->getCanvas()->restore();
}

static void sk_reset_state(int64_t sk_h) {
    SurfSlot *s = get_slot(sk_h);
    if (!s) return;
    s->surface->getCanvas()->restoreToCount(1);
    s->surface->getCanvas()->resetMatrix();
    s->stack.clear();
    s->state = SurfState{};
}

static void sk_translate(int64_t sk_h, double tx, double ty) {
    SurfSlot *s = get_slot(sk_h);
    if (s) s->surface->getCanvas()->translate(static_cast<SkScalar>(tx), static_cast<SkScalar>(ty));
}

static void sk_scale(int64_t sk_h, double sx, double sy) {
    SurfSlot *s = get_slot(sk_h);
    if (s) s->surface->getCanvas()->scale(static_cast<SkScalar>(sx), static_cast<SkScalar>(sy));
}

static void sk_rotate(int64_t sk_h, double rad) {
    SurfSlot *s = get_slot(sk_h);
    if (s) s->surface->getCanvas()->rotate(static_cast<SkScalar>(rad * 180.0 / kPi));
}

static void sk_concat(int64_t sk_h, double a, double b, double c, double d, double tx, double ty) {
    SurfSlot *s = get_slot(sk_h);
    if (!s) return;
    SkMatrix m;
    m.setAll(static_cast<SkScalar>(a), static_cast<SkScalar>(c), static_cast<SkScalar>(tx),
             static_cast<SkScalar>(b), static_cast<SkScalar>(d), static_cast<SkScalar>(ty),
             0, 0, 1);
    s->surface->getCanvas()->concat(m);
}

static void sk_set_alpha(int64_t sk_h, double alpha) {
    SurfSlot *s = get_slot(sk_h);
    if (s) s->state.alpha = std::clamp(alpha, 0.0, 1.0);
}

static void sk_mul_alpha(int64_t sk_h, double alpha) {
    SurfSlot *s = get_slot(sk_h);
    if (s) s->state.alpha = std::clamp(s->state.alpha * alpha, 0.0, 1.0);
}

static void sk_set_blend(int64_t sk_h, int mode) {
    SurfSlot *s = get_slot(sk_h);
    if (s) s->state.blend_mode = mode;
}

static void sk_clip_rect(int64_t sk_h, double x, double y, double w, double h) {
    SurfSlot *s = get_slot(sk_h);
    if (!s) return;
    s->surface->getCanvas()->clipRect(SkRect::MakeXYWH(x, y, w, h), SkClipOp::kIntersect, true);
}

static void sk_clip_path_svg(int64_t sk_h, const char *svg_d, int even_odd) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !svg_d || !svg_d[0]) return;
    SkPath path;
    if (!SkParsePath::FromSVGString(svg_d, &path)) return;
    path.setFillType(even_odd ? SkPathFillType::kEvenOdd : SkPathFillType::kWinding);
    s->surface->getCanvas()->clipPath(path, SkClipOp::kIntersect, true);
}

static void sk_fill_rect(int64_t sk_h, double x, double y, double w, double h, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0) return;
    SkPaint p = make_paint(s, rgba);
    s->surface->getCanvas()->drawRect(SkRect::MakeXYWH(x, y, w, h), p);
}

static void sk_fill_rrect(int64_t sk_h, double x, double y, double w, double h, double r, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0) return;
    SkPaint p = make_paint(s, rgba);
    draw_rrect_or_rect(s->surface->getCanvas(), x, y, w, h, r, p);
}

static void sk_stroke_rrect(int64_t sk_h, double x, double y, double w, double h, double r, double bw, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0 || bw <= 0) return;
    SkPaint p = make_paint(s, rgba);
    p.setStyle(SkPaint::kStroke_Style);
    p.setStrokeWidth(static_cast<SkScalar>(bw));
    double inset = bw * 0.5;
    draw_rrect_or_rect(s->surface->getCanvas(), x + inset, y + inset,
                       std::max(0.0, w - bw), std::max(0.0, h - bw), std::max(0.0, r - inset), p);
}

static void sk_fill_circle(int64_t sk_h, double cx, double cy, double r, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || r <= 0) return;
    s->surface->getCanvas()->drawCircle(cx, cy, r, make_paint(s, rgba));
}

static void sk_stroke_circle(int64_t sk_h, double cx, double cy, double r, double bw, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || r <= 0 || bw <= 0) return;
    SkPaint p = make_paint(s, rgba);
    p.setStyle(SkPaint::kStroke_Style);
    p.setStrokeWidth(static_cast<SkScalar>(bw));
    s->surface->getCanvas()->drawCircle(cx, cy, std::max(0.0, r - bw * 0.5), p);
}

static void sk_draw_line(int64_t sk_h, double x0, double y0, double x1, double y1, double sw, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || sw <= 0) return;
    SkPaint p = make_paint(s, rgba);
    p.setStyle(SkPaint::kStroke_Style);
    p.setStrokeCap(SkPaint::kRound_Cap);
    p.setStrokeWidth(static_cast<SkScalar>(sw));
    s->surface->getCanvas()->drawLine(x0, y0, x1, y1, p);
}

static void sk_fill_border_sides(int64_t sk_h, double x, double y, double w, double h,
                                 double bt, double br, double bb, double bl,
                                 int64_t ct, int64_t cr, int64_t cb, int64_t cl) {
    if (bt > 0 && (ct & 0xFF)) sk_fill_rect(sk_h, x, y, w, bt, ct);
    if (bb > 0 && (cb & 0xFF)) sk_fill_rect(sk_h, x, y + h - bb, w, bb, cb);
    if (bl > 0 && (cl & 0xFF)) sk_fill_rect(sk_h, x, y, bl, h, cl);
    if (br > 0 && (cr & 0xFF)) sk_fill_rect(sk_h, x + w - br, y, br, h, cr);
}

static void sk_fill_gradient_linear(int64_t sk_h, double x, double y, double w, double h, double r, double angle_deg, const char *stops_str) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0) return;
    ParsedStops st = parse_stops(stops_str, s->state.alpha);
    if (st.colors.empty()) return;
    double rad = (angle_deg - 90.0) * kPi / 180.0;
    double dx = std::cos(rad), dy = std::sin(rad);
    double cx = x + w * 0.5, cy = y + h * 0.5;
    double half_proj = std::abs(dx) * (w * 0.5) + std::abs(dy) * (h * 0.5);
    SkPoint pts[2] = {
        SkPoint::Make(static_cast<SkScalar>(cx - dx * half_proj), static_cast<SkScalar>(cy - dy * half_proj)),
        SkPoint::Make(static_cast<SkScalar>(cx + dx * half_proj), static_cast<SkScalar>(cy + dy * half_proj)),
    };
    SkPaint p;
    p.setAntiAlias(true);
    p.setBlendMode(to_sk_blend(s->state.blend_mode));
    p.setShader(SkGradientShader::MakeLinear(pts, st.colors.data(), st.pos.data(),
                                             static_cast<int>(st.colors.size()), SkTileMode::kClamp));
    draw_rrect_or_rect(s->surface->getCanvas(), x, y, w, h, r, p);
}

static void sk_fill_gradient_radial(int64_t sk_h, double x, double y, double w, double h, double r,
                                    double cx_rel, double cy_rel, double r_rel, const char *stops_str) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0) return;
    ParsedStops st = parse_stops(stops_str, s->state.alpha);
    if (st.colors.empty()) return;
    SkScalar gx = static_cast<SkScalar>(x + w * cx_rel);
    SkScalar gy = static_cast<SkScalar>(y + h * cy_rel);
    SkScalar grx = static_cast<SkScalar>(std::max(1.0, w * r_rel));
    SkScalar gry = static_cast<SkScalar>(std::max(1.0, h * r_rel));
    SkMatrix lm = SkMatrix::Translate(gx, gy);
    lm.preScale(1.0f, gry / grx);
    SkPaint p;
    p.setAntiAlias(true);
    p.setBlendMode(to_sk_blend(s->state.blend_mode));
    p.setShader(SkGradientShader::MakeRadial(SkPoint::Make(0, 0), grx, st.colors.data(), st.pos.data(),
                                             static_cast<int>(st.colors.size()), SkTileMode::kClamp, 0, &lm));
    draw_rrect_or_rect(s->surface->getCanvas(), x, y, w, h, r, p);
}

static void sk_fill_gradient_conic(int64_t sk_h, double x, double y, double w, double h, double r,
                                   double cx_rel, double cy_rel, double angle_deg, const char *stops_str) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0) return;
    ParsedStops st = parse_stops(stops_str, s->state.alpha);
    if (st.colors.empty()) return;
    SkScalar gx = static_cast<SkScalar>(x + w * cx_rel);
    SkScalar gy = static_cast<SkScalar>(y + h * cy_rel);
    SkMatrix lm = SkMatrix::RotateDeg(static_cast<SkScalar>(angle_deg - 90.0), SkPoint::Make(gx, gy));
    SkPaint p;
    p.setAntiAlias(true);
    p.setBlendMode(to_sk_blend(s->state.blend_mode));
    p.setShader(SkGradientShader::MakeSweep(gx, gy, st.colors.data(), st.pos.data(),
                                            static_cast<int>(st.colors.size()),
                                            SkTileMode::kClamp, 0, 360, 0, &lm));
    draw_rrect_or_rect(s->surface->getCanvas(), x, y, w, h, r, p);
}

static void sk_path_fill_svg(int64_t sk_h, const char *svg_d, int64_t rgba, int even_odd) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !svg_d || !svg_d[0]) return;
    SkPath path;
    if (!SkParsePath::FromSVGString(svg_d, &path)) return;
    path.setFillType(even_odd ? SkPathFillType::kEvenOdd : SkPathFillType::kWinding);
    s->surface->getCanvas()->drawPath(path, make_paint(s, rgba));
}

static void sk_path_stroke_svg(int64_t sk_h, const char *svg_d, double sw, int cap, int join, const char *dash_csv, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !svg_d || !svg_d[0] || sw <= 0) return;
    SkPath path;
    if (!SkParsePath::FromSVGString(svg_d, &path)) return;
    SkPaint p = make_paint(s, rgba);
    p.setStyle(SkPaint::kStroke_Style);
    p.setStrokeWidth(static_cast<SkScalar>(sw));
    p.setStrokeCap(cap == ARCA_CAP_ROUND ? SkPaint::kRound_Cap :
                   (cap == ARCA_CAP_SQUARE ? SkPaint::kSquare_Cap : SkPaint::kButt_Cap));
    p.setStrokeJoin(join == ARCA_JOIN_ROUND ? SkPaint::kRound_Join :
                    (join == ARCA_JOIN_BEVEL ? SkPaint::kBevel_Join : SkPaint::kMiter_Join));
    if (dash_csv && dash_csv[0]) {
        std::vector<SkScalar> intervals;
        const char *cp = dash_csv;
        while (*cp) {
            while (*cp == ' ' || *cp == ',') ++cp;
            if (!*cp) break;
            char *end = nullptr;
            double v = std::strtod(cp, &end);
            if (end == cp) break;
            intervals.push_back(static_cast<SkScalar>(std::max(0.0, v)));
            cp = end;
        }
        if (intervals.size() % 2 == 1) {
            std::vector<SkScalar> dup = intervals;
            intervals.insert(intervals.end(), dup.begin(), dup.end());
        }
        if (intervals.size() >= 2) {
            p.setPathEffect(SkDashPathEffect::Make(intervals, 0.0f));
        }
    }
    s->surface->getCanvas()->drawPath(path, p);
}

static int sk_path_op_svg(const char *d_a, const char *d_b, int op, char *out_buf, int out_cap) {
    if (!d_a || !d_b || !out_buf || out_cap <= 1) return 0;
    SkPath a, b, out;
    if (!SkParsePath::FromSVGString(d_a, &a) || !SkParsePath::FromSVGString(d_b, &b)) return 0;
    SkPathOp skop = kUnion_SkPathOp;
    switch (op) {
    case ARCA_PATHOP_DIFFERENCE:         skop = kDifference_SkPathOp; break;
    case ARCA_PATHOP_INTERSECT:          skop = kIntersect_SkPathOp; break;
    case ARCA_PATHOP_UNION:              skop = kUnion_SkPathOp; break;
    case ARCA_PATHOP_XOR:                skop = kXOR_SkPathOp; break;
    case ARCA_PATHOP_REVERSE_DIFFERENCE: skop = kReverseDifference_SkPathOp; break;
    default: break;
    }
    if (!Op(a, b, skop, &out)) return 0;
    SkString str = SkParsePath::ToSVGString(out);
    std::snprintf(out_buf, static_cast<size_t>(out_cap), "%s", str.c_str());
    return 1;
}

static void sk_box_shadow(int64_t sk_h, double x, double y, double w, double h, double r,
                          double ox, double oy, double blur, double spread, int64_t rgba) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0) return;
    SkCanvas *c = s->surface->getCanvas();
    c->save();
    SkRect card = SkRect::MakeXYWH(x, y, w, h);
    if (r > 0.5) {
        double rr = std::min(r, std::min(w, h) * 0.5);
        c->clipRRect(SkRRect::MakeRectXY(card, rr, rr), SkClipOp::kDifference, true);
    } else {
        c->clipRect(card, SkClipOp::kDifference, true);
    }
    SkPaint p = make_paint(s, rgba);
    if (blur > 0.25) {
        p.setMaskFilter(SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, static_cast<SkScalar>(blur * 0.5)));
    }
    draw_rrect_or_rect(c, x + ox - spread, y + oy - spread,
                       std::max(0.0, w + spread * 2.0), std::max(0.0, h + spread * 2.0),
                       std::max(0.0, r + spread), p);
    c->restore();
}

static void sk_blur(int64_t sk_h, double radius) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || radius < 0.35) return;
    sk_sp<SkImage> snap = s->surface->makeImageSnapshot();
    if (!snap) return;
    SkPaint p;
    p.setImageFilter(SkImageFilters::Blur(static_cast<SkScalar>(radius), static_cast<SkScalar>(radius), SkTileMode::kClamp, nullptr));
    SkCanvas *c = s->surface->getCanvas();
    c->save();
    c->resetMatrix();
    c->clear(SK_ColorTRANSPARENT);
    c->drawImage(snap, 0, 0, SkSamplingOptions(), &p);
    c->restore();
}

static void sk_backdrop_blur_rrect(int64_t sk_h, double x, double y, double w, double h, double r, double blur_r) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || w <= 0 || h <= 0 || blur_r < 0.35) return;
    SkCanvas *c = s->surface->getCanvas();
    c->save();
    SkRect rect = SkRect::MakeXYWH(x, y, w, h);
    if (r > 0.5) {
        double rr = std::min(r, std::min(w, h) * 0.5);
        c->clipRRect(SkRRect::MakeRectXY(rect, rr, rr), SkClipOp::kIntersect, true);
    } else {
        c->clipRect(rect, SkClipOp::kIntersect, true);
    }
    sk_sp<SkImageFilter> flt = SkImageFilters::Blur(static_cast<SkScalar>(blur_r), static_cast<SkScalar>(blur_r), SkTileMode::kClamp, nullptr);
    SkCanvas::SaveLayerRec rec(nullptr, nullptr, flt.get(), 0);
    c->saveLayer(rec);
    c->restore();
    c->restore();
}

static void sk_color_filter(int64_t sk_h, double brightness, double contrast, double saturate, double grayscale, double invert) {
    SurfSlot *s = get_slot(sk_h);
    if (!s) return;
    /* 4x5 row-major SkColorMatrix combining brightness, contrast, saturation, grayscale, invert */
    float b = static_cast<float>(brightness);
    float c = static_cast<float>(contrast);
    float sat = static_cast<float>(saturate);
    float gs = static_cast<float>(std::clamp(grayscale, 0.0, 1.0));
    float inv = static_cast<float>(std::clamp(invert, 0.0, 1.0));

    float eff_sat = sat * (1.0f - gs);
    float lr = 0.2126f, lg = 0.7152f, lb = 0.0722f;
    float s_inv = 1.0f - eff_sat;

    float m[20] = {
        (lr * s_inv + eff_sat), lg * s_inv, lb * s_inv, 0, 0,
        lr * s_inv, (lg * s_inv + eff_sat), lb * s_inv, 0, 0,
        lr * s_inv, lg * s_inv, (lb * s_inv + eff_sat), 0, 0,
        0, 0, 0, 1, 0
    };
    float scale = b * c * (1.0f - 2.0f * inv);
    float off = ((0.5f - 0.5f * c) * (1.0f - 2.0f * inv) + inv);
    for (int r = 0; r < 3; ++r) {
        m[r * 5 + 0] *= scale;
        m[r * 5 + 1] *= scale;
        m[r * 5 + 2] *= scale;
        m[r * 5 + 4] = off;
    }

    sk_sp<SkImage> snap = s->surface->makeImageSnapshot();
    if (!snap) return;
    SkPaint p;
    p.setColorFilter(SkColorFilters::Matrix(m));
    SkCanvas *cv = s->surface->getCanvas();
    cv->save();
    cv->resetMatrix();
    cv->clear(SK_ColorTRANSPARENT);
    cv->drawImage(snap, 0, 0, SkSamplingOptions(), &p);
    cv->restore();
}

static void sk_grain(int64_t sk_h, int64_t seed, double intensity) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || intensity <= 0.0) return;
    std::string sksl = R"(
        uniform float uSeed;
        uniform float uAmp;
        half4 main(float2 p) {
            float n = fract(sin(dot(p + uSeed, float2(12.9898, 78.233))) * 43758.5453);
            float d = (n * 2.0 - 1.0) * uAmp;
            return half4(d, d, d, abs(d));
        }
    )";
    auto res = SkRuntimeEffect::MakeForShader(SkString(sksl.c_str()));
    if (!res.effect) return;
    struct { float seed; float amp; } u = {
        static_cast<float>(seed % 10000),
        static_cast<float>(std::clamp(intensity, 0.0, 1.0) * 0.25)
    };
    sk_sp<SkShader> sh = res.effect->makeShader(SkData::MakeWithCopy(&u, sizeof(u)), nullptr, 0);
    SkPaint p;
    p.setShader(sh);
    p.setBlendMode(SkBlendMode::kPlus);
    SkCanvas *c = s->surface->getCanvas();
    c->save();
    c->resetMatrix();
    c->drawRect(SkRect::MakeIWH(s->w, s->h), p);
    c->restore();
}

static int sk_draw_sksl(int64_t sk_h, const char *sksl_src, double x, double y, double w, double h, const char *uniforms_csv) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !sksl_src || !sksl_src[0] || w <= 0 || h <= 0) return 0;
    auto res = SkRuntimeEffect::MakeForShader(SkString(sksl_src));
    if (!res.effect) return 0;
    std::vector<float> uvals;
    if (uniforms_csv && uniforms_csv[0]) {
        const char *cp = uniforms_csv;
        while (*cp) {
            while (*cp == ' ' || *cp == ',') ++cp;
            if (!*cp) break;
            char *end = nullptr;
            double v = std::strtod(cp, &end);
            if (end == cp) break;
            uvals.push_back(static_cast<float>(v));
            cp = end;
        }
    }
    size_t need = res.effect->uniformSize();
    std::vector<uint8_t> ubytes(need, 0);
    if (!uvals.empty() && need > 0) {
        std::memcpy(ubytes.data(), uvals.data(), std::min(need, uvals.size() * sizeof(float)));
    }
    sk_sp<SkData> udata = need > 0 ? SkData::MakeWithCopy(ubytes.data(), need) : nullptr;
    sk_sp<SkShader> shader = res.effect->makeShader(udata, nullptr, 0);
    if (!shader) return 0;
    SkPaint p;
    p.setShader(shader);
    p.setAlphaf(static_cast<float>(s->state.alpha));
    p.setBlendMode(to_sk_blend(s->state.blend_mode));
    s->surface->getCanvas()->drawRect(SkRect::MakeXYWH(x, y, w, h), p);
    return 1;
}

static void sk_blit_rgba(int64_t sk_h, const uint8_t *src_rgba, int src_w, int src_h,
                         double sx, double sy, double sw, double sh,
                         double dx, double dy, double dw, double dh,
                         double alpha, int blend_mode) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !src_rgba || src_w <= 0 || src_h <= 0 || dw <= 0 || dh <= 0) return;
    SkImageInfo info = SkImageInfo::Make(src_w, src_h, kRGBA_8888_SkColorType, kUnpremul_SkAlphaType);
    SkPixmap pm(info, src_rgba, static_cast<size_t>(src_w) * 4);
    sk_sp<SkImage> img = SkImages::RasterFromPixmapCopy(pm);
    if (!img) return;
    SkPaint p;
    p.setAlphaf(static_cast<float>(std::clamp(alpha * s->state.alpha, 0.0, 1.0)));
    p.setBlendMode(to_sk_blend(blend_mode));
    s->surface->getCanvas()->drawImageRect(
        img.get(),
        SkRect::MakeXYWH(sx, sy, sw, sh),
        SkRect::MakeXYWH(dx, dy, dw, dh),
        SkSamplingOptions(SkFilterMode::kLinear, SkMipmapMode::kNone),
        &p,
        SkCanvas::kFast_SrcRectConstraint
    );
}

static int64_t sk_font_register(const char *path, const char *family_alias, int weight) {
    if (!path || !path[0]) return 0;
    sk_sp<SkFontMgr> fm = get_font_mgr();
    sk_sp<SkTypeface> tf = fm->makeFromFile(path);
    if (!tf) return 0;
    CustomFont cf;
    cf.family = clean_family(family_alias);
    cf.weight = weight > 0 ? weight : 400;
    cf.typeface = std::move(tf);
    g_fonts.push_back(std::move(cf));
    return 1;
}

static double sk_font_measure(const char *text, const char *family, double size, int weight, double letter_spacing) {
    if (!text || !text[0]) return 0.0;
    sk_sp<SkTypeface> tf = resolve_typeface(family, weight);
    SkFont font(tf, static_cast<SkScalar>(size > 1.0 ? size : 16.0));
    font.setSubpixel(true);
    size_t len = std::strlen(text);
    double w = static_cast<double>(font.measureText(text, len, SkTextEncoding::kUTF8));
    if (std::abs(letter_spacing) > 0.01 && len > 1) {
        w += letter_spacing * static_cast<double>(font.countText(text, len, SkTextEncoding::kUTF8) - 1);
    }
    return w;
}

static void sk_font_draw(int64_t sk_h, const char *text, double x, double y,
                         const char *family, double size, int weight, int64_t rgba,
                         double letter_spacing, double max_w, int align) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || !text || !text[0]) return;
    double sz = size > 1.0 ? size : 16.0;
    double adv = sk_font_measure(text, family, sz, weight, letter_spacing);
    double draw_x = x;
    if (align == 1 && max_w > 0) draw_x += (max_w - adv) * 0.5;
    else if (align == 2 && max_w > 0) draw_x += (max_w - adv);

    sk_sp<SkTypeface> tf = resolve_typeface(family, weight);
    SkFont font(tf, static_cast<SkScalar>(sz));
    font.setSubpixel(true);
    font.setEdging(SkFont::Edging::kAntiAlias);
    SkFontMetrics metrics;
    font.getMetrics(&metrics);
    SkScalar baseline_y = static_cast<SkScalar>(y - metrics.fAscent);

    SkPaint p = make_paint(s, rgba);
    s->surface->getCanvas()->drawSimpleText(
        text, std::strlen(text), SkTextEncoding::kUTF8,
        static_cast<SkScalar>(draw_x), baseline_y, font, p
    );
}

static void sk_blur_layer_begin(int64_t sk_h, double x, double y, double w, double h, double sigma) {
    SurfSlot *s = get_slot(sk_h);
    if (!s) return;
    SkPaint p;
    p.setAlphaf(static_cast<float>(s->state.alpha));
    p.setBlendMode(to_sk_blend(s->state.blend_mode));
    if (sigma >= 0.35) {
        p.setImageFilter(SkImageFilters::Blur(static_cast<SkScalar>(sigma), static_cast<SkScalar>(sigma),
                                              SkTileMode::kClamp, nullptr));
    }
    double pad = std::ceil(sigma * 3.0) + 4.0;
    SkRect bounds = SkRect::MakeXYWH(x - pad, y - pad, w + pad * 2.0, h + pad * 2.0);
    SkCanvas::SaveLayerRec rec(&bounds, &p, 0);
    s->surface->getCanvas()->saveLayer(rec);
    s->stack.push_back(s->state);
    s->state.alpha = 1.0;
    s->state.blend_mode = ARCA_BLEND_NORMAL;
}

static void sk_blur_layer_end(int64_t sk_h) {
    SurfSlot *s = get_slot(sk_h);
    if (!s || s->stack.empty()) return;
    s->state = s->stack.back();
    s->stack.pop_back();
    s->surface->getCanvas()->restore();
}

static const ArcaSkiaApi kApi = {
    ARCA_SKIA_ABI_VERSION,
    /* caps */ (1 /* CPU */ | (ARCA_SKIA_HAS_GANESH ? 2 : 0) | (ARCA_SKIA_HAS_PARAGRAPH ? 4 : 0) | 8 /* PathOps */ | 16 /* SkSL */),
    sk_backend_info,
    sk_create,
    sk_destroy,
    sk_read_pixels_rgba,
    sk_write_pixels_rgba,
    sk_clear,
    sk_save,
    sk_restore,
    sk_reset_state,
    sk_translate,
    sk_scale,
    sk_rotate,
    sk_concat,
    sk_set_alpha,
    sk_mul_alpha,
    sk_set_blend,
    sk_clip_rect,
    sk_clip_path_svg,
    sk_fill_rect,
    sk_fill_rrect,
    sk_stroke_rrect,
    sk_fill_circle,
    sk_stroke_circle,
    sk_draw_line,
    sk_fill_border_sides,
    sk_fill_gradient_linear,
    sk_fill_gradient_radial,
    sk_fill_gradient_conic,
    sk_path_fill_svg,
    sk_path_stroke_svg,
    sk_path_op_svg,
    sk_box_shadow,
    sk_blur,
    sk_backdrop_blur_rrect,
    sk_color_filter,
    sk_grain,
    sk_draw_sksl,
    sk_blit_rgba,
    sk_font_register,
    sk_font_measure,
    sk_font_draw,
    sk_blur_layer_begin,
    sk_blur_layer_end,
};

} // namespace

extern "C" {
#if defined(__GNUC__) || defined(__clang__)
__attribute__((visibility("default")))
#endif
const ArcaSkiaApi *arca_skia_get_api(void) {
    return &kApi;
}
}
