/* Arca first-party media I/O, binary builder, FFmpeg stdin pipe, and POSIX worker spawning. */
#include "arca_raster.h"
#include "arca_skia.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

#define MAX_PIPES 32
#define MAX_BIN_BUFS 64

typedef struct {
    int in_use;
    FILE *fp;
    char *io_buf;
    uint8_t *yuv_scratch;
    size_t yuv_cap;
} ArcaPipeSlot;

typedef struct {
    int in_use;
    uint8_t *data;
    size_t len;
    size_t cap;
} ArcaBinBuf;

static ArcaPipeSlot g_pipes[MAX_PIPES];
static ArcaBinBuf g_bin_bufs[MAX_BIN_BUFS];
static char g_self_exe[PATH_MAX];
static char *g_read_text_buf = NULL;
static size_t g_read_text_cap = 0;

int64_t arca_media_pipe_open(const char *cmd) {
    if (!cmd || !cmd[0]) return 0;
    for (int i = 1; i < MAX_PIPES; i++) {
        if (!g_pipes[i].in_use) {
            FILE *fp = popen(cmd, "w");
            if (!fp) return 0;
            char *iob = (char *)malloc(4 * 1024 * 1024);
            if (iob) setvbuf(fp, iob, _IOFBF, 4 * 1024 * 1024);
            g_pipes[i].in_use = 1;
            g_pipes[i].fp = fp;
            g_pipes[i].io_buf = iob;
            g_pipes[i].yuv_scratch = NULL;
            g_pipes[i].yuv_cap = 0;
            return (int64_t)i;
        }
    }
    return 0;
}

int64_t arca_media_pipe_write_rgba(int64_t pipe_h, int64_t buf_h) {
    if (pipe_h <= 0 || pipe_h >= MAX_PIPES || !g_pipes[pipe_h].in_use) return 0;
    ArcaPixelBuf *b = arca_raster_get_buf(buf_h);
    if (!b || !b->pixels) return 0;
    arca_skia_sync_buf(buf_h, b->pixels, b->width, b->height);
    size_t n = (size_t)b->width * (size_t)b->height * 4;
    size_t w = fwrite(b->pixels, 1, n, g_pipes[pipe_h].fp);
    return w == n ? 1 : 0;
}

int64_t arca_media_pipe_write_yuv420(int64_t pipe_h, int64_t buf_h) {
    if (pipe_h <= 0 || pipe_h >= MAX_PIPES || !g_pipes[pipe_h].in_use) return 0;
    ArcaPixelBuf *b = arca_raster_get_buf(buf_h);
    if (!b || !b->pixels) return 0;
    arca_skia_sync_buf(buf_h, b->pixels, b->width, b->height);
    ArcaPipeSlot *p = &g_pipes[pipe_h];
    int w = b->width & ~1;
    int h = b->height & ~1;
    size_t yuv_len = (size_t)w * (size_t)h * 3 / 2;
    if (yuv_len > p->yuv_cap) {
        uint8_t *nb = (uint8_t *)realloc(p->yuv_scratch, yuv_len);
        if (!nb) return 0;
        p->yuv_scratch = nb;
        p->yuv_cap = yuv_len;
    }
    arca_raster_rgba_to_yuv420(b->pixels, b->width, b->height, p->yuv_scratch);
    size_t written = fwrite(p->yuv_scratch, 1, yuv_len, p->fp);
    return written == yuv_len ? 1 : 0;
}

int64_t arca_media_pipe_close(int64_t pipe_h) {
    if (pipe_h <= 0 || pipe_h >= MAX_PIPES || !g_pipes[pipe_h].in_use) return -1;
    ArcaPipeSlot *p = &g_pipes[pipe_h];
    fflush(p->fp);
    int st = pclose(p->fp);
    free(p->io_buf);
    free(p->yuv_scratch);
    memset(p, 0, sizeof(*p));
    if (WIFEXITED(st)) return (int64_t)WEXITSTATUS(st);
    return (int64_t)st;
}

int64_t arca_media_cpu_count(void) {
    long n = sysconf(_SC_NPROCESSORS_ONLN);
    return n > 0 ? (int64_t)n : 4;
}

int64_t arca_media_spawn_worker(const char *cmd) {
    if (!cmd || !cmd[0]) return -1;
    pid_t pid = fork();
    if (pid == 0) {
        execl("/bin/sh", "sh", "-c", cmd, (char *)NULL);
        _exit(127);
    }
    return (int64_t)pid;
}

int64_t arca_media_wait_worker(int64_t pid) {
    if (pid <= 0) return -1;
    int st = 0;
    if (waitpid((pid_t)pid, &st, 0) < 0) return -1;
    if (WIFEXITED(st)) return (int64_t)WEXITSTATUS(st);
    return -1;
}

int64_t arca_media_exec_status(const char *cmd) {
    if (!cmd || !cmd[0]) return -1;
    int st = system(cmd);
    if (WIFEXITED(st)) return (int64_t)WEXITSTATUS(st);
    return -1;
}

const char *arca_media_self_exe(void) {
    if (g_self_exe[0]) return g_self_exe;
    char tmp[PATH_MAX];
#ifdef __APPLE__
    uint32_t sz = (uint32_t)sizeof(tmp);
    if (_NSGetExecutablePath(tmp, &sz) == 0) {
        if (!realpath(tmp, g_self_exe)) snprintf(g_self_exe, sizeof(g_self_exe), "%s", tmp);
    }
#else
    ssize_t n = readlink("/proc/self/exe", tmp, sizeof(tmp) - 1);
    if (n > 0) {
        tmp[n] = '\0';
        if (!realpath(tmp, g_self_exe)) snprintf(g_self_exe, sizeof(g_self_exe), "%s", tmp);
    }
#endif
    return g_self_exe;
}

int64_t arca_media_mkdir_p(const char *path) {
    if (!path || !path[0]) return 0;
    char tmp[PATH_MAX];
    snprintf(tmp, sizeof(tmp), "%s", path);
    size_t len = strlen(tmp);
    if (len > 0 && tmp[len - 1] == '/') tmp[len - 1] = '\0';
    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            mkdir(tmp, 0755);
            *p = '/';
        }
    }
    if (mkdir(tmp, 0755) != 0 && errno != EEXIST) return 0;
    return 1;
}

int64_t arca_media_file_size(const char *path) {
    if (!path) return -1;
    struct stat st;
    if (stat(path, &st) != 0) return -1;
    return (int64_t)st.st_size;
}

int64_t arca_media_file_mtime_ms(const char *path) {
    if (!path) return 0;
    struct stat st;
    if (stat(path, &st) != 0) return 0;
#ifdef __APPLE__
    return (int64_t)st.st_mtimespec.tv_sec * 1000LL + (int64_t)(st.st_mtimespec.tv_nsec / 1000000LL);
#else
    return (int64_t)st.st_mtim.tv_sec * 1000LL + (int64_t)(st.st_mtim.tv_nsec / 1000000LL);
#endif
}

const char *arca_media_read_text(const char *path) {
    if (!path) return "";
    FILE *f = fopen(path, "rb");
    if (!f) return "";
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0 || sz > 64 * 1024 * 1024) { fclose(f); return ""; }
    if ((size_t)sz + 1 > g_read_text_cap) {
        size_t nc = (size_t)sz + 4096;
        char *nb = (char *)realloc(g_read_text_buf, nc);
        if (!nb) { fclose(f); return ""; }
        g_read_text_buf = nb;
        g_read_text_cap = nc;
    }
    size_t rd = fread(g_read_text_buf, 1, (size_t)sz, f);
    g_read_text_buf[rd] = '\0';
    fclose(f);
    return g_read_text_buf;
}

int64_t arca_media_write_text(const char *path, const char *text) {
    if (!path) return 0;
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    size_t n = text ? strlen(text) : 0;
    size_t w = n > 0 ? fwrite(text, 1, n, f) : 0;
    fclose(f);
    return w == n ? 1 : 0;
}

int64_t arca_media_monotonic_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000LL + (int64_t)(ts.tv_nsec / 1000000LL);
}

/* Binary buffer builder for pure-Arca H.264/MP4/WAV encoding */
static void bin_grow(ArcaBinBuf *b, size_t add) {
    if (b->len + add <= b->cap) return;
    size_t nc = b->cap ? b->cap * 2 : 65536;
    while (nc < b->len + add) nc *= 2;
    uint8_t *nd = (uint8_t *)realloc(b->data, nc);
    if (!nd) return;
    b->data = nd;
    b->cap = nc;
}

int64_t arca_media_bin_create(void) {
    for (int i = 1; i < MAX_BIN_BUFS; i++) {
        if (!g_bin_bufs[i].in_use) {
            memset(&g_bin_bufs[i], 0, sizeof(ArcaBinBuf));
            g_bin_bufs[i].in_use = 1;
            return (int64_t)i;
        }
    }
    return 0;
}

void arca_media_bin_push_u8(int64_t h, int64_t v) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return;
    ArcaBinBuf *b = &g_bin_bufs[h];
    bin_grow(b, 1);
    b->data[b->len++] = (uint8_t)(v & 0xFF);
}

void arca_media_bin_push_u16_be(int64_t h, int64_t v) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return;
    ArcaBinBuf *b = &g_bin_bufs[h];
    bin_grow(b, 2);
    b->data[b->len++] = (uint8_t)((v >> 8) & 0xFF);
    b->data[b->len++] = (uint8_t)(v & 0xFF);
}

void arca_media_bin_push_u16_le(int64_t h, int64_t v) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return;
    ArcaBinBuf *b = &g_bin_bufs[h];
    bin_grow(b, 2);
    b->data[b->len++] = (uint8_t)(v & 0xFF);
    b->data[b->len++] = (uint8_t)((v >> 8) & 0xFF);
}

void arca_media_bin_push_u32_be(int64_t h, int64_t v) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return;
    ArcaBinBuf *b = &g_bin_bufs[h];
    bin_grow(b, 4);
    b->data[b->len++] = (uint8_t)((v >> 24) & 0xFF);
    b->data[b->len++] = (uint8_t)((v >> 16) & 0xFF);
    b->data[b->len++] = (uint8_t)((v >> 8) & 0xFF);
    b->data[b->len++] = (uint8_t)(v & 0xFF);
}

void arca_media_bin_push_u32_le(int64_t h, int64_t v) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return;
    ArcaBinBuf *b = &g_bin_bufs[h];
    bin_grow(b, 4);
    b->data[b->len++] = (uint8_t)(v & 0xFF);
    b->data[b->len++] = (uint8_t)((v >> 8) & 0xFF);
    b->data[b->len++] = (uint8_t)((v >> 16) & 0xFF);
    b->data[b->len++] = (uint8_t)((v >> 24) & 0xFF);
}

void arca_media_bin_push_str(int64_t h, const char *s) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use || !s) return;
    size_t n = strlen(s);
    ArcaBinBuf *b = &g_bin_bufs[h];
    bin_grow(b, n);
    memcpy(b->data + b->len, s, n);
    b->len += n;
}

void arca_media_bin_patch_u32_be(int64_t h, int64_t off, int64_t v) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return;
    ArcaBinBuf *b = &g_bin_bufs[h];
    if (off < 0 || (size_t)off + 4 > b->len) return;
    b->data[off]     = (uint8_t)((v >> 24) & 0xFF);
    b->data[off + 1] = (uint8_t)((v >> 16) & 0xFF);
    b->data[off + 2] = (uint8_t)((v >> 8) & 0xFF);
    b->data[off + 3] = (uint8_t)(v & 0xFF);
}

void arca_media_bin_append_buf(int64_t dst_h, int64_t src_h) {
    if (dst_h <= 0 || dst_h >= MAX_BIN_BUFS || !g_bin_bufs[dst_h].in_use) return;
    if (src_h <= 0 || src_h >= MAX_BIN_BUFS || !g_bin_bufs[src_h].in_use) return;
    ArcaBinBuf *d = &g_bin_bufs[dst_h];
    ArcaBinBuf *s = &g_bin_bufs[src_h];
    if (s->len == 0) return;
    bin_grow(d, s->len);
    memcpy(d->data + d->len, s->data, s->len);
    d->len += s->len;
}

int64_t arca_media_bin_len(int64_t h) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return 0;
    return (int64_t)g_bin_bufs[h].len;
}

int64_t arca_media_bin_write_file(int64_t h, const char *path) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use || !path) return 0;
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    ArcaBinBuf *b = &g_bin_bufs[h];
    size_t w = b->len > 0 ? fwrite(b->data, 1, b->len, f) : 0;
    fclose(f);
    return w == b->len ? 1 : 0;
}

void arca_media_bin_destroy(int64_t h) {
    if (h <= 0 || h >= MAX_BIN_BUFS || !g_bin_bufs[h].in_use) return;
    free(g_bin_bufs[h].data);
    memset(&g_bin_bufs[h], 0, sizeof(ArcaBinBuf));
}

/* Fast CLI arg access delegating to arca_runtime's arca_env_argc / arca_env_argv */
extern int32_t arca_env_argc(void);
extern const char *arca_env_args(int index);

int64_t arca_media_argc(void) {
    return (int64_t)arca_env_argc();
}

const char *arca_media_argv(int64_t idx) {
    return arca_env_args((int)idx);
}

const char *arca_media_get_env(const char *name) {
    if (!name || !name[0]) return "";
    const char *v = getenv(name);
    return v ? v : "";
}

/* Frame-accurate `<video>` decoder via cached sequential FFmpeg RGBA pipe */
#define MAX_VID_SLOTS 16
typedef struct {
    int in_use;
    char path[PATH_MAX];
    int w, h;
    double fps;
    double cur_t;
    FILE *fp;
    int64_t buf_h;
} ArcaVideoSlot;

static ArcaVideoSlot g_vids[MAX_VID_SLOTS];

int64_t arca_media_video_frame(const char *path, double time_sec, int64_t w, int64_t h, double fps) {
    if (!path || !path[0] || w <= 0 || h <= 0) return 0;
    if (fps <= 0.1) fps = 30.0;
    if (time_sec < 0.0) time_sec = 0.0;

    ArcaVideoSlot *slot = NULL;
    for (int i = 0; i < MAX_VID_SLOTS; i++) {
        if (g_vids[i].in_use && strcmp(g_vids[i].path, path) == 0 && g_vids[i].w == (int)w && g_vids[i].h == (int)h) {
            slot = &g_vids[i];
            break;
        }
    }
    if (!slot) {
        for (int i = 0; i < MAX_VID_SLOTS; i++) {
            if (!g_vids[i].in_use) { slot = &g_vids[i]; break; }
        }
        if (!slot) return 0;
        memset(slot, 0, sizeof(*slot));
        slot->in_use = 1;
        snprintf(slot->path, sizeof(slot->path), "%s", path);
        slot->w = (int)w;
        slot->h = (int)h;
        slot->fps = fps;
        slot->cur_t = -999.0;
        slot->buf_h = arca_raster_alloc_buf((int)w, (int)h);
        if (slot->buf_h <= 0) { slot->in_use = 0; return 0; }
    }

    double frame_dt = 1.0 / slot->fps;
    /* Already decoded this exact frame? */
    if (slot->fp && fabs(time_sec - slot->cur_t) < frame_dt * 0.45) {
        return slot->buf_h;
    }

    ArcaPixelBuf *b = arca_raster_get_buf(slot->buf_h);
    if (!b || !b->pixels) return 0;
    size_t need = (size_t)slot->w * (size_t)slot->h * 4;

    /* If non-sequential seek or backward seek, reopen FFmpeg stream at `time_sec` */
    if (!slot->fp || time_sec < slot->cur_t || (time_sec - slot->cur_t) > frame_dt * 6.0) {
        if (slot->fp) { pclose(slot->fp); slot->fp = NULL; }
        char cmd[PATH_MAX + 512];
        snprintf(cmd, sizeof(cmd),
                 "ffmpeg -v error -ss %.4f -i \"%s\" -vf \"fps=%.4f,scale=%d:%d:flags=bilinear\" -f rawvideo -pix_fmt rgba - 2>/dev/null",
                 time_sec, path, slot->fps, slot->w, slot->h);
        slot->fp = popen(cmd, "r");
        if (!slot->fp) return 0;
        size_t got = fread(b->pixels, 1, need, slot->fp);
        if (got < need) { pclose(slot->fp); slot->fp = NULL; return 0; }
        slot->cur_t = time_sec;
        return slot->buf_h;
    }

    /* Sequential forward advance (reads 1..5 frames directly from open pipe!) */
    int steps = (int)round((time_sec - slot->cur_t) / frame_dt);
    if (steps < 1) steps = 1;
    for (int s = 0; s < steps; s++) {
        size_t got = fread(b->pixels, 1, need, slot->fp);
        if (got < need) {
            pclose(slot->fp);
            slot->fp = NULL;
            break;
        }
        slot->cur_t += frame_dt;
    }
    return slot->buf_h;
}
