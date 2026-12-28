/* Native Headless WebGL2 (GLSL ES 3.00) Offscreen FBO Engine for ArcaMotion.
 * - macOS: built-in OpenGL.framework (CGL 3.2/4.1 Core Profile + GLSL 300 es -> 330 core shim), 0 external deps.
 * - Linux: dlopen("libEGL.so.1") + dlopen("libGLESv2.so.2") surfaceless EGL + GLESv3 (GPU or Mesa llvmpipe), 0 link deps.
 */
#include "arca_raster.h"
#include <ctype.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void arca_raster_destroy(int64_t h);
extern int64_t arca_raster_load_image(const char *path);
extern void arca_raster_exec_canvas_cmds(int64_t h, const char *cmds, double ox, double oy, double sx, double sy);

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION 1
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl3.h>
#define ARCA_GL_APPLE 1
#elif defined(__linux__)
#include <dlfcn.h>
#define ARCA_GL_LINUX 1
#endif

#define MAX_GL_CTXS 16
#define MAX_GL_OBJS 512

typedef struct {
    int in_use;
    int width, height;
    int64_t buf_h;
#ifdef ARCA_GL_APPLE
    CGLContextObj cgl;
    GLuint fbo, color_tex, depth_rb;
    GLuint default_vao;
    GLuint bound_vao;
    GLuint shaders[MAX_GL_OBJS];
    GLuint programs[MAX_GL_OBJS];
    GLuint buffers[MAX_GL_OBJS];
    GLuint vaos[MAX_GL_OBJS];
    GLuint textures[MAX_GL_OBJS];
    int n_shaders, n_programs, n_buffers, n_vaos, n_textures;
#elif defined(ARCA_GL_LINUX)
    void *egl_dpy;
    void *egl_ctx;
    unsigned int fbo, color_tex, depth_rb;
    unsigned int default_vao;
    unsigned int bound_vao;
    unsigned int shaders[MAX_GL_OBJS];
    unsigned int programs[MAX_GL_OBJS];
    unsigned int buffers[MAX_GL_OBJS];
    unsigned int vaos[MAX_GL_OBJS];
    unsigned int textures[MAX_GL_OBJS];
    int n_shaders, n_programs, n_buffers, n_vaos, n_textures;
#endif
} ArcaGlCtx;

static ArcaGlCtx g_gl[MAX_GL_CTXS];

#ifdef ARCA_GL_LINUX
/* Minimal dlopen EGL + GLES3 loader so binary has ZERO hard libEGL/libGLESv2 link dependency */
typedef void *EGLDisplay;
typedef void *EGLContext;
typedef void *EGLSurface;
typedef void *EGLConfig;
typedef unsigned int EGLenum;
typedef int EGLint;
typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef int GLint;
typedef int GLsizei;
typedef unsigned char GLboolean;
typedef float GLfloat;
typedef unsigned int GLbitfield;
typedef ptrdiff_t GLsizeiptr;
typedef char GLchar;

static int g_egl_init_done = 0;
static int g_egl_ok = 0;
static EGLDisplay (*p_eglGetPlatformDisplay)(EGLenum, void *, const intptr_t *);
static EGLDisplay (*p_eglGetDisplay)(void *);
static int (*p_eglInitialize)(EGLDisplay, EGLint *, EGLint *);
static int (*p_eglBindAPI)(EGLenum);
static int (*p_eglChooseConfig)(EGLDisplay, const EGLint *, EGLConfig *, EGLint, EGLint *);
static EGLContext (*p_eglCreateContext)(EGLDisplay, EGLConfig, EGLContext, const EGLint *);
static int (*p_eglMakeCurrent)(EGLDisplay, EGLSurface, EGLSurface, EGLContext);
static int (*p_eglDestroyContext)(EGLDisplay, EGLContext);

static void (*p_glGenFramebuffers)(GLsizei, GLuint *);
static void (*p_glBindFramebuffer)(GLenum, GLuint);
static void (*p_glFramebufferTexture2D)(GLenum, GLenum, GLenum, GLuint, GLint);
static void (*p_glGenRenderbuffers)(GLsizei, GLuint *);
static void (*p_glBindRenderbuffer)(GLenum, GLuint);
static void (*p_glRenderbufferStorage)(GLenum, GLenum, GLsizei, GLsizei);
static void (*p_glFramebufferRenderbuffer)(GLenum, GLenum, GLenum, GLuint);
static GLuint (*p_glCreateShader)(GLenum);
static void (*p_glShaderSource)(GLuint, GLsizei, const GLchar *const *, const GLint *);
static void (*p_glCompileShader)(GLuint);
static void (*p_glGetShaderiv)(GLuint, GLenum, GLint *);
static void (*p_glGetShaderInfoLog)(GLuint, GLsizei, GLsizei *, GLchar *);
static GLuint (*p_glCreateProgram)(void);
static void (*p_glAttachShader)(GLuint, GLuint);
static void (*p_glLinkProgram)(GLuint);
static void (*p_glGetProgramiv)(GLuint, GLenum, GLint *);
static void (*p_glUseProgram)(GLuint);
static void (*p_glGetActiveUniform)(GLuint, GLuint, GLsizei, GLsizei *, GLint *, GLenum *, GLchar *);
static GLint (*p_glGetUniformLocation)(GLuint, const GLchar *);
static GLint (*p_glGetAttribLocation)(GLuint, const GLchar *);
static void (*p_glGenBuffers)(GLsizei, GLuint *);
static void (*p_glBindBuffer)(GLenum, GLuint);
static void (*p_glBufferData)(GLenum, GLsizeiptr, const void *, GLenum);
static void (*p_glGenVertexArrays)(GLsizei, GLuint *);
static void (*p_glBindVertexArray)(GLuint);
static void (*p_glEnableVertexAttribArray)(GLuint);
static void (*p_glVertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void *);
static void (*p_glVertexAttribDivisor)(GLuint, GLuint);
static void (*p_glGenTextures)(GLsizei, GLuint *);
static void (*p_glActiveTexture)(GLenum);
static void (*p_glBindTexture)(GLenum, GLuint);
static void (*p_glPixelStorei)(GLenum, GLint);
static void (*p_glTexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *);
static void (*p_glTexParameteri)(GLenum, GLenum, GLint);
static void (*p_glGenerateMipmap)(GLenum);
static void (*p_glViewport)(GLint, GLint, GLsizei, GLsizei);
static void (*p_glClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
static void (*p_glClear)(GLbitfield);
static void (*p_glEnable)(GLenum);
static void (*p_glDisable)(GLenum);
static void (*p_glDepthFunc)(GLenum);
static void (*p_glBlendFunc)(GLenum, GLenum);
static void (*p_glUniform1i)(GLint, GLint);
static void (*p_glUniform1f)(GLint, GLfloat);
static void (*p_glUniform2f)(GLint, GLfloat, GLfloat);
static void (*p_glUniform3f)(GLint, GLfloat, GLfloat, GLfloat);
static void (*p_glUniform4f)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
static void (*p_glUniformMatrix4fv)(GLint, GLsizei, GLboolean, const GLfloat *);
static void (*p_glDrawArrays)(GLenum, GLint, GLsizei);
static void (*p_glDrawElements)(GLenum, GLsizei, GLenum, const void *);
static void (*p_glDrawArraysInstanced)(GLenum, GLint, GLsizei, GLsizei);
static void (*p_glDrawElementsInstanced)(GLenum, GLsizei, GLenum, const void *, GLsizei);
static void (*p_glReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *);
static void (*p_glFinish)(void);

static int linux_load_egl_gles(void) {
    if (g_egl_init_done) return g_egl_ok;
    g_egl_init_done = 1;
    void *hegl = dlopen("libEGL.so.1", RTLD_LAZY | RTLD_LOCAL);
    if (!hegl) hegl = dlopen("libEGL.so", RTLD_LAZY | RTLD_LOCAL);
    void *hgl = dlopen("libGLESv2.so.2", RTLD_LAZY | RTLD_LOCAL);
    if (!hgl) hgl = dlopen("libGLESv2.so", RTLD_LAZY | RTLD_LOCAL);
    if (!hegl || !hgl) return 0;

    p_eglGetPlatformDisplay = dlsym(hegl, "eglGetPlatformDisplay");
    p_eglGetDisplay = dlsym(hegl, "eglGetDisplay");
    p_eglInitialize = dlsym(hegl, "eglInitialize");
    p_eglBindAPI = dlsym(hegl, "eglBindAPI");
    p_eglChooseConfig = dlsym(hegl, "eglChooseConfig");
    p_eglCreateContext = dlsym(hegl, "eglCreateContext");
    p_eglMakeCurrent = dlsym(hegl, "eglMakeCurrent");
    p_eglDestroyContext = dlsym(hegl, "eglDestroyContext");

    p_glGenFramebuffers = dlsym(hgl, "glGenFramebuffers");
    p_glBindFramebuffer = dlsym(hgl, "glBindFramebuffer");
    p_glFramebufferTexture2D = dlsym(hgl, "glFramebufferTexture2D");
    p_glGenRenderbuffers = dlsym(hgl, "glGenRenderbuffers");
    p_glBindRenderbuffer = dlsym(hgl, "glBindRenderbuffer");
    p_glRenderbufferStorage = dlsym(hgl, "glRenderbufferStorage");
    p_glFramebufferRenderbuffer = dlsym(hgl, "glFramebufferRenderbuffer");
    p_glCreateShader = dlsym(hgl, "glCreateShader");
    p_glShaderSource = dlsym(hgl, "glShaderSource");
    p_glCompileShader = dlsym(hgl, "glCompileShader");
    p_glGetShaderiv = dlsym(hgl, "glGetShaderiv");
    p_glGetShaderInfoLog = dlsym(hgl, "glGetShaderInfoLog");
    p_glCreateProgram = dlsym(hgl, "glCreateProgram");
    p_glAttachShader = dlsym(hgl, "glAttachShader");
    p_glLinkProgram = dlsym(hgl, "glLinkProgram");
    p_glGetProgramiv = dlsym(hgl, "glGetProgramiv");
    p_glUseProgram = dlsym(hgl, "glUseProgram");
    p_glGetActiveUniform = dlsym(hgl, "glGetActiveUniform");
    p_glGetUniformLocation = dlsym(hgl, "glGetUniformLocation");
    p_glGetAttribLocation = dlsym(hgl, "glGetAttribLocation");
    p_glGenBuffers = dlsym(hgl, "glGenBuffers");
    p_glBindBuffer = dlsym(hgl, "glBindBuffer");
    p_glBufferData = dlsym(hgl, "glBufferData");
    p_glGenVertexArrays = dlsym(hgl, "glGenVertexArrays");
    p_glBindVertexArray = dlsym(hgl, "glBindVertexArray");
    p_glEnableVertexAttribArray = dlsym(hgl, "glEnableVertexAttribArray");
    p_glVertexAttribPointer = dlsym(hgl, "glVertexAttribPointer");
    p_glVertexAttribDivisor = dlsym(hgl, "glVertexAttribDivisor");
    p_glGenTextures = dlsym(hgl, "glGenTextures");
    p_glActiveTexture = dlsym(hgl, "glActiveTexture");
    p_glBindTexture = dlsym(hgl, "glBindTexture");
    p_glPixelStorei = dlsym(hgl, "glPixelStorei");
    p_glTexImage2D = dlsym(hgl, "glTexImage2D");
    p_glTexParameteri = dlsym(hgl, "glTexParameteri");
    p_glGenerateMipmap = dlsym(hgl, "glGenerateMipmap");
    p_glViewport = dlsym(hgl, "glViewport");
    p_glClearColor = dlsym(hgl, "glClearColor");
    p_glClear = dlsym(hgl, "glClear");
    p_glEnable = dlsym(hgl, "glEnable");
    p_glDisable = dlsym(hgl, "glDisable");
    p_glDepthFunc = dlsym(hgl, "glDepthFunc");
    p_glBlendFunc = dlsym(hgl, "glBlendFunc");
    p_glUniform1i = dlsym(hgl, "glUniform1i");
    p_glUniform1f = dlsym(hgl, "glUniform1f");
    p_glUniform2f = dlsym(hgl, "glUniform2f");
    p_glUniform3f = dlsym(hgl, "glUniform3f");
    p_glUniform4f = dlsym(hgl, "glUniform4f");
    p_glUniformMatrix4fv = dlsym(hgl, "glUniformMatrix4fv");
    p_glDrawArrays = dlsym(hgl, "glDrawArrays");
    p_glDrawElements = dlsym(hgl, "glDrawElements");
    p_glDrawArraysInstanced = dlsym(hgl, "glDrawArraysInstanced");
    p_glDrawElementsInstanced = dlsym(hgl, "glDrawElementsInstanced");
    p_glReadPixels = dlsym(hgl, "glReadPixels");
    p_glFinish = dlsym(hgl, "glFinish");

    g_egl_ok = (p_eglInitialize && p_eglCreateContext && p_eglMakeCurrent && p_glCreateProgram && p_glDrawArraysInstanced && p_glReadPixels) ? 1 : 0;
    return g_egl_ok;
}

#define GL_FRAMEBUFFER 0x8D40
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_DEPTH_ATTACHMENT 0x8D00
#define GL_RENDERBUFFER 0x8D41
#define GL_DEPTH_COMPONENT24 0x81A6
#define GL_TEXTURE_2D 0x0DE1
#define GL_RGBA 0x1908
#define GL_RGB 0x1907
#define GL_RED 0x1903
#define GL_R8 0x8229
#define GL_UNSIGNED_BYTE 0x1401
#define GL_NEAREST 0x2600
#define GL_LINEAR 0x2601
#define GL_TEXTURE_MIN_FILTER 0x2801
#define GL_TEXTURE_MAG_FILTER 0x2800
#define GL_UNPACK_ALIGNMENT 0x0CF5
#endif

const char *arca_gl_backend_info(void) {
#ifdef ARCA_GL_APPLE
    return "macOS CGL OpenGL 4.1 Core (headless FBO)";
#elif defined(ARCA_GL_LINUX)
    return linux_load_egl_gles() ? "Linux EGL/GLESv3 (headless surfaceless FBO)" : "unavailable (install libegl1 libgles2)";
#else
    return "unavailable";
#endif
}

static ArcaGlCtx *gl_get(int64_t h) {
    if (h <= 0 || h >= MAX_GL_CTXS || !g_gl[h].in_use) return NULL;
    return &g_gl[h];
}

static void gl_make_current(ArcaGlCtx *c) {
    if (!c) return;
#ifdef ARCA_GL_APPLE
    CGLSetCurrentContext(c->cgl);
    glBindFramebuffer(GL_FRAMEBUFFER, c->fbo);
#elif defined(ARCA_GL_LINUX)
    if (g_egl_ok && c->egl_dpy && c->egl_ctx) {
        p_eglMakeCurrent(c->egl_dpy, NULL, NULL, c->egl_ctx);
        p_glBindFramebuffer(GL_FRAMEBUFFER, c->fbo);
    }
#endif
}

#ifdef ARCA_GL_APPLE
/* Translate GLSL ES 3.00 -> OpenGL 3.30 Core (strips `precision ...;` and updates `#version`) */
static char *translate_es300_to_gl330(const char *src) {
    if (!src) return strdup("");
    size_t len = strlen(src);
    char *out = (char *)malloc(len + 128);
    if (!out) return strdup("");
    char *w = out;
    const char *p = src;
    int saw_ver = 0;
    while (*p) {
        const char *nl = strchr(p, '\n');
        size_t llen = nl ? (size_t)(nl - p) : strlen(p);
        const char *t = p;
        while (t < p + llen && (*t == ' ' || *t == '\t')) t++;
        if (strncmp(t, "#version", 8) == 0) {
            memcpy(w, "#version 330 core\n", 18);
            w += 18;
            saw_ver = 1;
        } else if (strncmp(t, "precision ", 10) == 0) {
            /* Strip GLSL ES precision qualifiers */
        } else {
            memcpy(w, p, llen);
            w += llen;
            if (nl) *w++ = '\n';
        }
        if (!nl) break;
        p = nl + 1;
    }
    *w = '\0';
    if (!saw_ver) {
        char *pref = (char *)malloc(strlen(out) + 32);
        if (pref) {
            sprintf(pref, "#version 330 core\n%s", out);
            free(out);
            return pref;
        }
    }
    return out;
}
#endif

int64_t arca_gl_create(int64_t w, int64_t h) {
    if (w <= 0 || h <= 0 || w > 8192 || h > 8192) return 0;
    for (int i = 1; i < MAX_GL_CTXS; i++) {
        if (!g_gl[i].in_use) {
            ArcaGlCtx *c = &g_gl[i];
            memset(c, 0, sizeof(*c));
            c->width = (int)w;
            c->height = (int)h;
            c->buf_h = arca_raster_alloc_buf((int)w, (int)h);
            if (c->buf_h <= 0) return 0;

#ifdef ARCA_GL_APPLE
            CGLPixelFormatAttribute attrs[] = {
                kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core,
                kCGLPFAColorSize, (CGLPixelFormatAttribute)24,
                kCGLPFAAlphaSize, (CGLPixelFormatAttribute)8,
                kCGLPFADepthSize, (CGLPixelFormatAttribute)24,
                kCGLPFAAccelerated,
                kCGLPFAAllowOfflineRenderers,
                (CGLPixelFormatAttribute)0
            };
            CGLPixelFormatObj pix = NULL;
            GLint npix = 0;
            if (CGLChoosePixelFormat(attrs, &pix, &npix) != kCGLNoError || !pix) {
                /* Fallback to Apple Software Renderer if GPU unavailable */
                CGLPixelFormatAttribute sw_attrs[] = {
                    kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core,
                    kCGLPFARendererID, (CGLPixelFormatAttribute)kCGLRendererGenericFloatID,
                    (CGLPixelFormatAttribute)0
                };
                if (CGLChoosePixelFormat(sw_attrs, &pix, &npix) != kCGLNoError || !pix) {
                    arca_raster_destroy(c->buf_h);
                    return 0;
                }
            }
            if (CGLCreateContext(pix, NULL, &c->cgl) != kCGLNoError || !c->cgl) {
                CGLReleasePixelFormat(pix);
                arca_raster_destroy(c->buf_h);
                return 0;
            }
            CGLReleasePixelFormat(pix);
            CGLSetCurrentContext(c->cgl);

            glGenFramebuffers(1, &c->fbo);
            glBindFramebuffer(GL_FRAMEBUFFER, c->fbo);

            glGenTextures(1, &c->color_tex);
            glBindTexture(GL_TEXTURE_2D, c->color_tex);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, c->width, c->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, c->color_tex, 0);

            glGenRenderbuffers(1, &c->depth_rb);
            glBindRenderbuffer(GL_RENDERBUFFER, c->depth_rb);
            glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, c->width, c->height);
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, c->depth_rb);

            glGenVertexArrays(1, &c->default_vao);
            glBindVertexArray(c->default_vao);
            glViewport(0, 0, c->width, c->height);
            c->in_use = 1;
            return (int64_t)i;
#elif defined(ARCA_GL_LINUX)
            if (!linux_load_egl_gles()) { arca_raster_destroy(c->buf_h); return 0; }
            EGLDisplay dpy = NULL;
            if (p_eglGetPlatformDisplay) dpy = p_eglGetPlatformDisplay(0x31DD /* EGL_PLATFORM_SURFACELESS_MESA */, NULL, NULL);
            if (!dpy && p_eglGetDisplay) dpy = p_eglGetDisplay(NULL);
            EGLint maj = 0, min = 0;
            if (!dpy || !p_eglInitialize(dpy, &maj, &min)) { arca_raster_destroy(c->buf_h); return 0; }
            p_eglBindAPI(0x30A0 /* EGL_OPENGL_ES_API */);
            const EGLint cfg_a[] = { 0x3040, 0x0040 /* ES3 */, 0x3033, 0x0001, 0x3038 };
            EGLConfig cfg = NULL; EGLint nc = 0;
            p_eglChooseConfig(dpy, cfg_a, &cfg, 1, &nc);
            const EGLint ctx_a[] = { 0x3098, 3, 0x3038 };
            EGLContext ectx = p_eglCreateContext(dpy, cfg, NULL, ctx_a);
            if (!ectx) { arca_raster_destroy(c->buf_h); return 0; }
            p_eglMakeCurrent(dpy, NULL, NULL, ectx);
            c->egl_dpy = dpy; c->egl_ctx = ectx;

            p_glGenFramebuffers(1, &c->fbo);
            p_glBindFramebuffer(GL_FRAMEBUFFER, c->fbo);
            p_glGenTextures(1, &c->color_tex);
            p_glBindTexture(GL_TEXTURE_2D, c->color_tex);
            p_glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, c->width, c->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
            p_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            p_glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, c->color_tex, 0);
            p_glGenRenderbuffers(1, &c->depth_rb);
            p_glBindRenderbuffer(GL_RENDERBUFFER, c->depth_rb);
            p_glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, c->width, c->height);
            p_glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, c->depth_rb);
            p_glGenVertexArrays(1, &c->default_vao);
            p_glBindVertexArray(c->default_vao);
            p_glViewport(0, 0, c->width, c->height);
            c->in_use = 1;
            return (int64_t)i;
#else
            arca_raster_destroy(c->buf_h);
            return 0;
#endif
        }
    }
    return 0;
}

int64_t arca_gl_buf_handle(int64_t gl_h) {
    ArcaGlCtx *c = gl_get(gl_h);
    return c ? c->buf_h : 0;
}

int64_t arca_gl_cmd_i(int64_t gl_h, const char *op, int64_t a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5) {
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c || !op) return 0;
    gl_make_current(c);

#ifdef ARCA_GL_APPLE
#define GLF(fn) fn
#elif defined(ARCA_GL_LINUX)
#define GLF(fn) p_##fn
#endif

#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    if (strcmp(op, "createShader") == 0) {
        if (c->n_shaders + 1 >= MAX_GL_OBJS) return 0;
        GLuint id = GLF(glCreateShader)((GLenum)a0);
        int idx = ++c->n_shaders;
        c->shaders[idx] = id;
        return idx;
    } else if (strcmp(op, "compileShader") == 0) {
        if (a0 > 0 && a0 <= c->n_shaders) GLF(glCompileShader)(c->shaders[a0]);
        return 0;
    } else if (strcmp(op, "getShaderParameter") == 0) {
        GLint v = 0;
        if (a0 > 0 && a0 <= c->n_shaders) GLF(glGetShaderiv)(c->shaders[a0], (GLenum)a1, &v);
        return v;
    } else if (strcmp(op, "createProgram") == 0) {
        if (c->n_programs + 1 >= MAX_GL_OBJS) return 0;
        GLuint id = GLF(glCreateProgram)();
        int idx = ++c->n_programs;
        c->programs[idx] = id;
        return idx;
    } else if (strcmp(op, "attachShader") == 0) {
        if (a0 > 0 && a0 <= c->n_programs && a1 > 0 && a1 <= c->n_shaders)
            GLF(glAttachShader)(c->programs[a0], c->shaders[a1]);
        return 0;
    } else if (strcmp(op, "linkProgram") == 0) {
        if (a0 > 0 && a0 <= c->n_programs) GLF(glLinkProgram)(c->programs[a0]);
        return 0;
    } else if (strcmp(op, "getProgramParameter") == 0) {
        GLint v = 0;
        if (a0 > 0 && a0 <= c->n_programs) GLF(glGetProgramiv)(c->programs[a0], (GLenum)a1, &v);
        return v;
    } else if (strcmp(op, "useProgram") == 0) {
        GLF(glUseProgram)((a0 > 0 && a0 <= c->n_programs) ? c->programs[a0] : 0);
        return 0;
    } else if (strcmp(op, "createBuffer") == 0) {
        if (c->n_buffers + 1 >= MAX_GL_OBJS) return 0;
        GLuint id = 0; GLF(glGenBuffers)(1, &id);
        int idx = ++c->n_buffers;
        c->buffers[idx] = id;
        return idx;
    } else if (strcmp(op, "bindBuffer") == 0) {
        GLuint id = (a1 > 0 && a1 <= c->n_buffers) ? c->buffers[a1] : 0;
        GLF(glBindBuffer)((GLenum)a0, id);
        return 0;
    } else if (strcmp(op, "createVertexArray") == 0) {
        if (c->n_vaos + 1 >= MAX_GL_OBJS) return 0;
        GLuint id = 0; GLF(glGenVertexArrays)(1, &id);
        int idx = ++c->n_vaos;
        c->vaos[idx] = id;
        return idx;
    } else if (strcmp(op, "bindVertexArray") == 0) {
        GLuint id = (a0 > 0 && a0 <= c->n_vaos) ? c->vaos[a0] : c->default_vao;
        c->bound_vao = id;
        GLF(glBindVertexArray)(id);
        return 0;
    } else if (strcmp(op, "enableVertexAttribArray") == 0) {
        if (a0 >= 0) GLF(glEnableVertexAttribArray)((GLuint)a0);
        return 0;
    } else if (strcmp(op, "vertexAttribPointer") == 0) {
        if (a0 >= 0) GLF(glVertexAttribPointer)((GLuint)a0, (GLint)a1, (GLenum)a2, (GLboolean)a3, (GLsizei)a4, (const void *)(intptr_t)a5);
        return 0;
    } else if (strcmp(op, "vertexAttribDivisor") == 0) {
        if (a0 >= 0) GLF(glVertexAttribDivisor)((GLuint)a0, (GLuint)a1);
        return 0;
    } else if (strcmp(op, "createTexture") == 0) {
        if (c->n_textures + 1 >= MAX_GL_OBJS) return 0;
        GLuint id = 0; GLF(glGenTextures)(1, &id);
        int idx = ++c->n_textures;
        c->textures[idx] = id;
        return idx;
    } else if (strcmp(op, "activeTexture") == 0) {
        GLF(glActiveTexture)((GLenum)a0);
        return 0;
    } else if (strcmp(op, "bindTexture") == 0) {
        GLuint id = (a1 > 0 && a1 <= c->n_textures) ? c->textures[a1] : 0;
        GLF(glBindTexture)((GLenum)a0, id);
        return 0;
    } else if (strcmp(op, "pixelStorei") == 0) {
        if (a0 == 0x0CF5 /* GL_UNPACK_ALIGNMENT */) GLF(glPixelStorei)((GLenum)a0, (GLint)a1);
        return 0;
    } else if (strcmp(op, "texParameteri") == 0) {
        GLF(glTexParameteri)((GLenum)a0, (GLenum)a1, (GLint)a2);
        return 0;
    } else if (strcmp(op, "generateMipmap") == 0) {
        GLF(glGenerateMipmap)((GLenum)a0);
        return 0;
    } else if (strcmp(op, "viewport") == 0) {
        GLF(glViewport)((GLint)a0, (GLint)a1, (GLsizei)a2, (GLsizei)a3);
        return 0;
    } else if (strcmp(op, "clear") == 0) {
        GLF(glClear)((GLbitfield)a0);
        return 0;
    } else if (strcmp(op, "enable") == 0) {
        GLF(glEnable)((GLenum)a0);
        return 0;
    } else if (strcmp(op, "disable") == 0) {
        GLF(glDisable)((GLenum)a0);
        return 0;
    } else if (strcmp(op, "depthFunc") == 0) {
        GLF(glDepthFunc)((GLenum)a0);
        return 0;
    } else if (strcmp(op, "blendFunc") == 0) {
        GLF(glBlendFunc)((GLenum)a0, (GLenum)a1);
        return 0;
    } else if (strcmp(op, "uniform1i") == 0) {
        if (a0 >= 0) GLF(glUniform1i)((GLint)a0, (GLint)a1);
        return 0;
    } else if (strcmp(op, "drawArrays") == 0) {
        GLF(glDrawArrays)((GLenum)a0, (GLint)a1, (GLsizei)a2);
        return 0;
    } else if (strcmp(op, "drawElements") == 0) {
        GLF(glDrawElements)((GLenum)a0, (GLsizei)a1, (GLenum)a2, (const void *)(intptr_t)a3);
        return 0;
    } else if (strcmp(op, "drawArraysInstanced") == 0) {
        GLF(glDrawArraysInstanced)((GLenum)a0, (GLint)a1, (GLsizei)a2, (GLsizei)a3);
        return 0;
    } else if (strcmp(op, "drawElementsInstanced") == 0) {
        GLF(glDrawElementsInstanced)((GLenum)a0, (GLsizei)a1, (GLenum)a2, (const void *)(intptr_t)a3, (GLsizei)a4);
        return 0;
    }
#endif
    return 0;
}

void arca_gl_cmd_f(int64_t gl_h, const char *op, int64_t loc, double f0, double f1, double f2, double f3) {
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c || !op) return;
    gl_make_current(c);
#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    if (strcmp(op, "clearColor") == 0) {
        GLF(glClearColor)((GLfloat)f0, (GLfloat)f1, (GLfloat)f2, (GLfloat)f3);
    } else if (strcmp(op, "uniform1f") == 0) {
        if (loc >= 0) GLF(glUniform1f)((GLint)loc, (GLfloat)f0);
    } else if (strcmp(op, "uniform2f") == 0) {
        if (loc >= 0) GLF(glUniform2f)((GLint)loc, (GLfloat)f0, (GLfloat)f1);
    } else if (strcmp(op, "uniform3f") == 0) {
        if (loc >= 0) GLF(glUniform3f)((GLint)loc, (GLfloat)f0, (GLfloat)f1, (GLfloat)f2);
    } else if (strcmp(op, "uniform4f") == 0) {
        if (loc >= 0) GLF(glUniform4f)((GLint)loc, (GLfloat)f0, (GLfloat)f1, (GLfloat)f2, (GLfloat)f3);
    }
#endif
}

static char g_gl_str_res[1024];

int64_t arca_gl_cmd_s(int64_t gl_h, const char *op, int64_t a0, const char *s0, const char *s1) {
    (void)s1;
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c || !op) return -1;
    gl_make_current(c);
#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    if (strcmp(op, "shaderSource") == 0 && a0 > 0 && a0 <= c->n_shaders) {
#ifdef ARCA_GL_APPLE
        char *tr = translate_es300_to_gl330(s0 ? s0 : "");
        const char *ptrs[1] = { tr };
        GLF(glShaderSource)(c->shaders[a0], 1, ptrs, NULL);
        free(tr);
#else
        const char *ptrs[1] = { s0 ? s0 : "" };
        GLF(glShaderSource)(c->shaders[a0], 1, ptrs, NULL);
#endif
        return 0;
    } else if (strcmp(op, "getUniformLocation") == 0 && a0 > 0 && a0 <= c->n_programs) {
        return (int64_t)GLF(glGetUniformLocation)(c->programs[a0], s0 ? s0 : "");
    } else if (strcmp(op, "getAttribLocation") == 0 && a0 > 0 && a0 <= c->n_programs) {
        return (int64_t)GLF(glGetAttribLocation)(c->programs[a0], s0 ? s0 : "");
    }
#endif
    return -1;
}

const char *arca_gl_query_str(int64_t gl_h, const char *op, int64_t a0, int64_t a1) {
    g_gl_str_res[0] = '\0';
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c || !op) return g_gl_str_res;
    gl_make_current(c);
#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    if (strcmp(op, "getActiveUniformName") == 0 && a0 > 0 && a0 <= c->n_programs) {
        GLsizei len = 0; GLint sz = 0; GLenum tp = 0;
        GLF(glGetActiveUniform)(c->programs[a0], (GLuint)a1, sizeof(g_gl_str_res) - 1, &len, &sz, &tp, g_gl_str_res);
        g_gl_str_res[len] = '\0';
    } else if (strcmp(op, "getShaderInfoLog") == 0 && a0 > 0 && a0 <= c->n_shaders) {
        GLsizei len = 0;
        GLF(glGetShaderInfoLog)(c->shaders[a0], sizeof(g_gl_str_res) - 1, &len, g_gl_str_res);
        g_gl_str_res[len] = '\0';
    }
#endif
    return g_gl_str_res;
}

void arca_gl_cmd_bytes(int64_t gl_h, const char *op, int64_t a0, int64_t a1, int64_t a2, int64_t a3, const void *ptr, size_t nbytes) {
    (void)a2; (void)a3;
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c || !op || !ptr) return;
    gl_make_current(c);
#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    if (strcmp(op, "bufferData") == 0) {
        GLF(glBufferData)((GLenum)a0, (GLsizeiptr)nbytes, ptr, (GLenum)a1);
    } else if (strcmp(op, "uniformMatrix4fv") == 0) {
        if (a0 >= 0 && nbytes >= 64) GLF(glUniformMatrix4fv)((GLint)a0, 1, (GLboolean)a1, (const GLfloat *)ptr);
    }
#endif
}

int64_t arca_gl_tex_image_file(int64_t gl_h, int64_t target, int64_t level, int64_t int_fmt, int64_t fmt, const char *path) {
    (void)int_fmt; (void)fmt;
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c || !path || !path[0]) return 0;
    int64_t ih = arca_raster_load_image(path);
    if (ih <= 0) return 0;
    ArcaPixelBuf *b = arca_raster_get_buf(ih);
    if (!b || !b->pixels) { arca_raster_destroy(ih); return 0; }
    gl_make_current(c);
#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    GLF(glPixelStorei)(GL_UNPACK_ALIGNMENT, 1);
    GLF(glTexImage2D)((GLenum)target, (GLint)level, GL_RGBA, b->width, b->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, b->pixels);
#endif
    arca_raster_destroy(ih);
    return 1;
}

int64_t arca_gl_tex_image_canvas2d(int64_t gl_h, int64_t target, int64_t level, int64_t int_fmt, int64_t fmt, int64_t w, int64_t h, const char *cmds) {
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c || w <= 0 || h <= 0) return 0;
    int64_t tmp = arca_raster_alloc_buf((int)w, (int)h);
    if (tmp <= 0) return 0;
    if (cmds && cmds[0]) {
        arca_raster_exec_canvas_cmds(tmp, cmds, 0.0, 0.0, 1.0, 1.0);
    }
    ArcaPixelBuf *b = arca_raster_get_buf(tmp);
    gl_make_current(c);
#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    GLF(glPixelStorei)(GL_UNPACK_ALIGNMENT, 1);
    if (int_fmt == GL_R8 || fmt == GL_RED) {
        size_t np = (size_t)w * (size_t)h;
        uint8_t *r8 = (uint8_t *)malloc(np);
        if (r8) {
            for (size_t i = 0; i < np; i++) r8[i] = b->pixels[i * 4];
            GLF(glTexImage2D)((GLenum)target, (GLint)level, GL_R8, (GLsizei)w, (GLsizei)h, 0, GL_RED, GL_UNSIGNED_BYTE, r8);
            free(r8);
        }
    } else {
        GLF(glTexImage2D)((GLenum)target, (GLint)level, GL_RGBA, (GLsizei)w, (GLsizei)h, 0, GL_RGBA, GL_UNSIGNED_BYTE, b->pixels);
    }
#endif
    arca_raster_destroy(tmp);
    return 1;
}

int64_t arca_gl_readback(int64_t gl_h) {
    ArcaGlCtx *c = gl_get(gl_h);
    if (!c) return 0;
    ArcaPixelBuf *b = arca_raster_get_buf(c->buf_h);
    if (!b || !b->pixels) return 0;
    gl_make_current(c);
#if defined(ARCA_GL_APPLE) || defined(ARCA_GL_LINUX)
    GLF(glFinish)();
    size_t row_bytes = (size_t)c->width * 4;
    uint8_t *raw = (uint8_t *)malloc(row_bytes * (size_t)c->height);
    if (!raw) return 0;
    GLF(glPixelStorei)(GL_UNPACK_ALIGNMENT, 1);
    GLF(glReadPixels)(0, 0, c->width, c->height, GL_RGBA, GL_UNSIGNED_BYTE, raw);
    /* Flip Y from OpenGL bottom-up to ArcaPixelBuf top-down, and unpremultiply if alpha < 255 */
    for (int y = 0; y < c->height; y++) {
        const uint8_t *sr = raw + (size_t)(c->height - 1 - y) * row_bytes;
        uint8_t *dr = b->pixels + (size_t)y * row_bytes;
        for (int x = 0; x < c->width; x++) {
            uint8_t a = sr[x*4+3];
            if (a == 255 || a == 0) {
                dr[x*4+0] = sr[x*4+0];
                dr[x*4+1] = sr[x*4+1];
                dr[x*4+2] = sr[x*4+2];
                dr[x*4+3] = a;
            } else {
                uint32_t r = (uint32_t)sr[x*4+0] * 255 / a;
                uint32_t g = (uint32_t)sr[x*4+1] * 255 / a;
                uint32_t bl = (uint32_t)sr[x*4+2] * 255 / a;
                dr[x*4+0] = (uint8_t)(r > 255 ? 255 : r);
                dr[x*4+1] = (uint8_t)(g > 255 ? 255 : g);
                dr[x*4+2] = (uint8_t)(bl > 255 ? 255 : bl);
                dr[x*4+3] = a;
            }
        }
    }
    free(raw);
#endif
    return c->buf_h;
}
