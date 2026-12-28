/* Dynamic runtime loader (`dlopen`) for optional Skia backend plugin (`libarca_skia.{dylib,so}`).
 * Keeps the default ArcaMotion binary tiny (~466 KB macOS / ~1.15 MB Linux tarball) with ZERO
 * compile-time C++/gn/ninja dependency, mirroring Linux EGL/GLESv3 loading in `arca_webgl.c`.
 */
#include "arca_skia.h"
#include "arca_raster.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__) || defined(__linux__)
#include <dlfcn.h>
#define ARCA_SKIA_POSIX_DL 1
extern const char *arca_media_self_exe(void);
#endif

static int g_load_tried = 0;
static const ArcaSkiaApi *g_api = NULL;
static int g_mode = ARCA_RASTER_MODE_AUTO;
static int64_t g_sk_handles[ARCA_RASTER_MAX_BUFS];
static int g_sk_dirty[ARCA_RASTER_MAX_BUFS];
static char g_sk_info[256];

#ifdef ARCA_SKIA_POSIX_DL
static void *try_open_lib(const char *path) {
    if (!path || !path[0]) return NULL;
    return dlopen(path, RTLD_LAZY | RTLD_LOCAL);
}

static void dir_of_path(const char *src, char *out, size_t cap) {
    if (!src || !out || cap == 0) return;
    strncpy(out, src, cap - 1);
    out[cap - 1] = '\0';
    char *slash = strrchr(out, '/');
    if (slash) *slash = '\0';
    else out[0] = '\0';
}
#endif

int arca_skia_load(void) {
    if (g_load_tried) return g_api != NULL;
    g_load_tried = 1;

#ifdef ARCA_SKIA_POSIX_DL
#ifdef __APPLE__
    const char *lib_name = "libarca_skia.dylib";
#else
    const char *lib_name = "libarca_skia.so";
#endif
    void *hdl = NULL;
    const char *env_path = getenv("ARCAMOTION_SKIA_LIB");
    if (env_path && env_path[0]) {
        hdl = try_open_lib(env_path);
    }
    if (!hdl) {
        const char *exe = arca_media_self_exe();
        if (exe && exe[0]) {
            char d1[1024], d2[1024], cand[1280];
            dir_of_path(exe, d1, sizeof(d1));
            if (d1[0]) {
                snprintf(cand, sizeof(cand), "%s/%s", d1, lib_name);
                hdl = try_open_lib(cand);
                if (!hdl) {
                    dir_of_path(d1, d2, sizeof(d2));
                    if (d2[0]) {
                        snprintf(cand, sizeof(cand), "%s/lib/%s", d2, lib_name);
                        hdl = try_open_lib(cand);
                    }
                }
            }
        }
    }
    if (!hdl) {
        const char *home = getenv("HOME");
        if (home && home[0]) {
            char cand[1280];
            snprintf(cand, sizeof(cand), "%s/.local/lib/arcamotion/%s", home, lib_name);
            hdl = try_open_lib(cand);
        }
    }
    if (!hdl) {
        hdl = try_open_lib(lib_name);
    }
    if (!hdl) {
        return 0;
    }

    ArcaSkiaGetApiFn get_fn = (ArcaSkiaGetApiFn)dlsym(hdl, "arca_skia_get_api");
    if (!get_fn) {
        dlclose(hdl);
        return 0;
    }
    const ArcaSkiaApi *api = get_fn();
    if (!api || api->abi_version != ARCA_SKIA_ABI_VERSION || !api->create || !api->destroy) {
        dlclose(hdl);
        return 0;
    }
    g_api = api;
    return 1;
#else
    return 0;
#endif
}

int arca_skia_is_available(void) {
    return arca_skia_load();
}

int arca_skia_active(void) {
    return (g_api != NULL) && (g_mode == ARCA_RASTER_MODE_SKIA_CPU || g_mode == ARCA_RASTER_MODE_SKIA_GPU);
}

int arca_skia_mode(void) {
    return g_mode;
}

const ArcaSkiaApi *arca_skia_api(void) {
    return g_api;
}

int64_t arca_raster_set_backend(const char *mode) {
    if (!mode || !mode[0] || strcmp(mode, "auto") == 0) {
        const char *env_m = getenv("ARCAMOTION_RASTER");
        if (env_m && env_m[0] && strcmp(env_m, "auto") != 0) {
            return arca_raster_set_backend(env_m);
        }
        g_mode = ARCA_RASTER_MODE_AUTO;
        return 1;
    }
    if (strcmp(mode, "native") == 0) {
        g_mode = ARCA_RASTER_MODE_NATIVE;
        return 1;
    }
    if (strcmp(mode, "skia") == 0 || strcmp(mode, "skia-cpu") == 0) {
        if (!arca_skia_load()) return 0;
        g_mode = ARCA_RASTER_MODE_SKIA_CPU;
        return 1;
    }
    if (strcmp(mode, "skia-gpu") == 0) {
        if (!arca_skia_load()) return 0;
        if ((g_api->caps & 2) == 0) return 0; /* plugin lacks GPU Ganesh backend */
        g_mode = ARCA_RASTER_MODE_SKIA_GPU;
        return 1;
    }
    return 0;
}

const char *arca_skia_backend_info(void) {
    if (!arca_skia_load()) {
#ifdef __APPLE__
        return "unavailable (optional: drop libarca_skia.dylib next to arcamotion or set ARCAMOTION_SKIA_LIB)";
#elif defined(__linux__)
        return "unavailable (optional: drop libarca_skia.so next to arcamotion or set ARCAMOTION_SKIA_LIB)";
#else
        return "unavailable (unsupported platform)";
#endif
    }
    int use_gpu = (g_mode == ARCA_RASTER_MODE_SKIA_GPU);
    if (g_api->backend_info) {
        const char *s = g_api->backend_info(use_gpu);
        if (s && s[0]) {
            snprintf(g_sk_info, sizeof(g_sk_info), "%s", s);
            return g_sk_info;
        }
    }
    return (g_api->caps & 2) ? "Skia (CPU + GPU Ganesh)" : "Skia (CPU Raster)";
}

int64_t arca_skia_buf_create(int64_t buf_h, int w, int h) {
    if (!arca_skia_active() || buf_h <= 0 || buf_h >= ARCA_RASTER_MAX_BUFS) return 0;
    int use_gpu = (g_mode == ARCA_RASTER_MODE_SKIA_GPU) ? 1 : 0;
    int64_t sh = g_api->create(w, h, use_gpu);
    if (sh <= 0 && use_gpu) {
        /* Fallback to Skia CPU surface only if GPU surface allocation fails mid-run */
        sh = g_api->create(w, h, 0);
    }
    g_sk_handles[buf_h] = sh;
    g_sk_dirty[buf_h] = 0;
    return sh;
}

void arca_skia_buf_destroy(int64_t buf_h) {
    if (buf_h <= 0 || buf_h >= ARCA_RASTER_MAX_BUFS) return;
    if (g_sk_handles[buf_h] > 0 && g_api && g_api->destroy) {
        g_api->destroy(g_sk_handles[buf_h]);
    }
    g_sk_handles[buf_h] = 0;
    g_sk_dirty[buf_h] = 0;
}

int64_t arca_skia_buf_handle(int64_t buf_h) {
    if (!arca_skia_active() || buf_h <= 0 || buf_h >= ARCA_RASTER_MAX_BUFS) return 0;
    return g_sk_handles[buf_h];
}

void arca_skia_mark_dirty(int64_t buf_h) {
    if (buf_h > 0 && buf_h < ARCA_RASTER_MAX_BUFS) g_sk_dirty[buf_h] = 1;
}

void arca_skia_sync_buf(int64_t buf_h, uint8_t *pixels, int w, int h) {
    if (!arca_skia_active() || !pixels || buf_h <= 0 || buf_h >= ARCA_RASTER_MAX_BUFS) return;
    int64_t sh = g_sk_handles[buf_h];
    if (sh > 0 && g_sk_dirty[buf_h] && g_api->read_pixels_rgba) {
        g_api->read_pixels_rgba(sh, pixels, w, h);
        g_sk_dirty[buf_h] = 0;
    }
}

void arca_skia_push_buf_pixels(int64_t buf_h, const uint8_t *pixels, int w, int h) {
    if (!arca_skia_active() || !pixels || buf_h <= 0 || buf_h >= ARCA_RASTER_MAX_BUFS) return;
    int64_t sh = g_sk_handles[buf_h];
    if (sh <= 0) return;
    if (g_api->write_pixels_rgba) {
        g_api->write_pixels_rgba(sh, pixels, w, h);
        g_sk_dirty[buf_h] = 0;
    } else if (g_api->blit_rgba) {
        if (g_api->save) g_api->save(sh);
        g_api->clear(sh, 0);
        g_api->blit_rgba(sh, pixels, w, h, 0, 0, w, h, 0, 0, w, h, 1.0, ARCA_BLEND_NORMAL);
        if (g_api->restore) g_api->restore(sh);
        g_sk_dirty[buf_h] = 0;
    }
}
