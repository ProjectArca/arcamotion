/* Pure-C SVG <filter> DAG Executor for ArcaMotion.
 * Supports: feGaussianBlur, feColorMatrix, feOffset, feComposite (over/in/out/atop/xor/arithmetic),
 * feMerge, feFlood, feTurbulence (Perlin fractalNoise/turbulence), feDisplacementMap.
 */
#include "arca_raster.h"
#include "arca_skia.h"
#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void arca_raster_destroy(int64_t h);
extern void arca_raster_blur(int64_t h, double radius);
extern void arca_raster_translate(int64_t h, double tx, double ty);
extern void arca_raster_blit(int64_t dst_h, int64_t src_h, double dx, double dy, double dw, double dh, double alpha, int64_t blend_mode);

typedef struct {
    int in_use;
    int64_t dst_h;
    int64_t layer_h;
    int rx, ry, rw, rh;
} SvgFilterFrame;

#define MAX_FLT_STACK 16
static SvgFilterFrame g_flt_stack[MAX_FLT_STACK];
static int g_flt_depth = 0;

static inline int cl_i(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline uint8_t cl_u8(double v) {
    if (v <= 0.0) return 0;
    if (v >= 255.0) return 255;
    return (uint8_t)round(v);
}

int64_t arca_raster_svg_filter_begin(int64_t dst_h, double x, double y, double w, double h) {
    ArcaPixelBuf *dst = arca_raster_get_buf(dst_h);
    if (!dst || g_flt_depth >= MAX_FLT_STACK) return 0;
    int rx = cl_i((int)floor(x), 0, dst->width);
    int ry = cl_i((int)floor(y), 0, dst->height);
    int rx1 = cl_i((int)ceil(x + w), 0, dst->width);
    int ry1 = cl_i((int)ceil(y + h), 0, dst->height);
    int rw = rx1 - rx;
    int rh = ry1 - ry;
    if (rw <= 0 || rh <= 0) return 0;

    int64_t lh = arca_raster_alloc_buf(rw, rh);
    if (lh <= 0) return 0;
    arca_raster_translate(lh, (double)(-rx), (double)(-ry));

    SvgFilterFrame *fr = &g_flt_stack[g_flt_depth++];
    fr->in_use = 1;
    fr->dst_h = dst_h;
    fr->layer_h = lh;
    fr->rx = rx; fr->ry = ry; fr->rw = rw; fr->rh = rh;
    return lh;
}

typedef struct {
    char name[48];
    int64_t buf_h;
} NamedBuf;

static int64_t clone_buf(int64_t src_h) {
    ArcaPixelBuf *s = arca_raster_get_buf(src_h);
    if (!s) return 0;
    int64_t nh = arca_raster_alloc_buf(s->width, s->height);
    ArcaPixelBuf *d = arca_raster_get_buf(nh);
    if (!d) return 0;
    memcpy(d->pixels, s->pixels, (size_t)s->width * (size_t)s->height * 4);
    return nh;
}

static int64_t find_named(NamedBuf *nb, int n, const char *name, int64_t src_graphic, int64_t src_alpha, int64_t last_h) {
    if (!name || !name[0]) return last_h > 0 ? last_h : src_graphic;
    if (strcmp(name, "SourceGraphic") == 0) return src_graphic;
    if (strcmp(name, "SourceAlpha") == 0) return src_alpha;
    for (int i = n - 1; i >= 0; i--) {
        if (strcmp(nb[i].name, name) == 0) return nb[i].buf_h;
    }
    return last_h > 0 ? last_h : src_graphic;
}

static void store_named(NamedBuf *nb, int *n, int max_n, const char *name, int64_t buf_h) {
    if (!name || !name[0]) return;
    for (int i = 0; i < *n; i++) {
        if (strcmp(nb[i].name, name) == 0) {
            nb[i].buf_h = buf_h;
            return;
        }
    }
    if (*n < max_n) {
        snprintf(nb[*n].name, sizeof(nb[*n].name), "%s", name);
        nb[*n].buf_h = buf_h;
        (*n)++;
    }
}

/* Fast deterministic 2D gradient noise for feTurbulence */
static inline uint32_t hash2d(int x, int y, uint32_t seed) {
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + seed * 1442695041u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

static inline double vnoise(double x, double y, uint32_t seed) {
    int xi = (int)floor(x), yi = (int)floor(y);
    double xf = x - xi, yf = y - yi;
    double u = xf * xf * (3.0 - 2.0 * xf);
    double v = yf * yf * (3.0 - 2.0 * yf);
    double n00 = (double)(hash2d(xi, yi, seed) & 0xFFFFu) / 65535.0;
    double n10 = (double)(hash2d(xi + 1, yi, seed) & 0xFFFFu) / 65535.0;
    double n01 = (double)(hash2d(xi, yi + 1, seed) & 0xFFFFu) / 65535.0;
    double n11 = (double)(hash2d(xi + 1, yi + 1, seed) & 0xFFFFu) / 65535.0;
    double nx0 = n00 + (n10 - n00) * u;
    double nx1 = n01 + (n11 - n01) * u;
    return nx0 + (nx1 - nx0) * v;
}

static int64_t exec_turbulence(int w, int h, double bfx, double bfy, int octaves, int seed, int is_fractal) {
    int64_t out_h = arca_raster_alloc_buf(w, h);
    ArcaPixelBuf *ob = arca_raster_get_buf(out_h);
    if (!ob) return 0;
    if (octaves < 1) octaves = 1;
    if (octaves > 6) octaves = 6;
    for (int py = 0; py < h; py++) {
        uint8_t *row = ob->pixels + (size_t)py * (size_t)w * 4;
        for (int px = 0; px < w; px++) {
            double ch_val[4] = {0.0, 0.0, 0.0, 0.0};
            for (int c = 0; c < 4; c++) {
                double fx = bfx, fy = bfy, amp = 0.5, sum = 0.0, norm = 0.0;
                uint32_t sd = (uint32_t)(seed * 97 + c * 31 + 17);
                for (int o = 0; o < octaves; o++) {
                    double n = vnoise((double)px * fx, (double)py * fy, sd + (uint32_t)o * 13u);
                    if (!is_fractal) n = fabs(n * 2.0 - 1.0);
                    sum += n * amp;
                    norm += amp;
                    fx *= 2.0; fy *= 2.0; amp *= 0.5;
                }
                ch_val[c] = norm > 0.0 ? sum / norm : 0.5;
            }
            row[px * 4 + 0] = cl_u8(ch_val[0] * 255.0);
            row[px * 4 + 1] = cl_u8(ch_val[1] * 255.0);
            row[px * 4 + 2] = cl_u8(ch_val[2] * 255.0);
            row[px * 4 + 3] = cl_u8(ch_val[3] * 255.0);
        }
    }
    return out_h;
}

static void split_fields(const char *line, char fields[][256], int max_f, int *out_n) {
    int nf = 0;
    const char *p = line;
    while (nf < max_f) {
        const char *bar = strchr(p, '|');
        size_t len = bar ? (size_t)(bar - p) : strlen(p);
        if (len >= 255) len = 255;
        memcpy(fields[nf], p, len);
        fields[nf][len] = '\0';
        nf++;
        if (!bar) break;
        p = bar + 1;
    }
    *out_n = nf;
}

int64_t arca_raster_svg_filter_end(int64_t layer_h, const char *ops_spec) {
    if (g_flt_depth <= 0) return 0;
    SvgFilterFrame fr = g_flt_stack[--g_flt_depth];
    ArcaPixelBuf *sg = arca_raster_get_buf(layer_h);
    if (!sg) return fr.dst_h;
    arca_skia_sync_buf(layer_h, sg->pixels, sg->width, sg->height);

    int w = sg->width, h = sg->height;
    size_t npix = (size_t)w * (size_t)h;

    /* Create SourceAlpha (RGB=0, A=SourceGraphic.A) */
    int64_t sa_h = arca_raster_alloc_buf(w, h);
    ArcaPixelBuf *sa = arca_raster_get_buf(sa_h);
    if (sa) {
        for (size_t i = 0; i < npix; i++) {
            sa->pixels[i * 4 + 0] = 0;
            sa->pixels[i * 4 + 1] = 0;
            sa->pixels[i * 4 + 2] = 0;
            sa->pixels[i * 4 + 3] = sg->pixels[i * 4 + 3];
        }
    }

    NamedBuf nbufs[32];
    int n_named = 0;
    int64_t owned[64];
    int n_owned = 0;
    if (sa_h > 0) owned[n_owned++] = sa_h;

    int64_t last_h = layer_h;

    if (ops_spec && ops_spec[0]) {
        const char *cur = ops_spec;
        while (*cur) {
            const char *nl = strchr(cur, '\n');
            size_t llen = nl ? (size_t)(nl - cur) : strlen(cur);
            char line[1024];
            if (llen >= sizeof(line)) llen = sizeof(line) - 1;
            memcpy(line, cur, llen);
            line[llen] = '\0';
            cur = nl ? nl + 1 : cur + llen;
            if (llen < 3) continue;

            char f[10][256];
            int nf = 0;
            split_fields(line, f, 10, &nf);
            if (nf < 2) continue;

            if (strcmp(f[0], "BLUR") == 0 && nf >= 5) {
                int64_t in_h = find_named(nbufs, n_named, f[1], layer_h, sa_h, last_h);
                double sd = atof(f[2]);
                int64_t out_h = clone_buf(in_h);
                if (out_h > 0) {
                    if (sd >= 0.3) arca_raster_blur(out_h, sd * 1.45);
                    if (n_owned < 64) owned[n_owned++] = out_h;
                    store_named(nbufs, &n_named, 32, f[4], out_h);
                    last_h = out_h;
                }
            } else if (strcmp(f[0], "CMAT") == 0 && nf >= 4) {
                int64_t in_h = find_named(nbufs, n_named, f[1], layer_h, sa_h, last_h);
                ArcaPixelBuf *ib = arca_raster_get_buf(in_h);
                int64_t out_h = arca_raster_alloc_buf(w, h);
                ArcaPixelBuf *ob = arca_raster_get_buf(out_h);
                if (ib && ob) {
                    double m[20];
                    for (int k = 0; k < 20; k++) m[k] = 0.0;
                    const char *p = f[2];
                    int mi = 0;
                    while (*p && mi < 20) {
                        while (*p == ' ' || *p == ',' || *p == '\t') p++;
                        if (!*p) break;
                        char *ep = NULL;
                        m[mi++] = strtod(p, &ep);
                        if (!ep || ep == p) break;
                        p = ep;
                    }
                    const uint8_t *sp = ib->pixels;
                    uint8_t *dp = ob->pixels;
                    for (size_t i = 0; i < npix; i++) {
                        double r = sp[i*4+0] * (1.0/255.0);
                        double g = sp[i*4+1] * (1.0/255.0);
                        double b = sp[i*4+2] * (1.0/255.0);
                        double a = sp[i*4+3] * (1.0/255.0);
                        double nr = m[0]*r + m[1]*g + m[2]*b + m[3]*a + m[4];
                        double ng = m[5]*r + m[6]*g + m[7]*b + m[8]*a + m[9];
                        double nbv= m[10]*r + m[11]*g + m[12]*b + m[13]*a + m[14];
                        double na = m[15]*r + m[16]*g + m[17]*b + m[18]*a + m[19];
                        dp[i*4+0] = cl_u8(nr * 255.0);
                        dp[i*4+1] = cl_u8(ng * 255.0);
                        dp[i*4+2] = cl_u8(nbv * 255.0);
                        dp[i*4+3] = cl_u8(na * 255.0);
                    }
                    if (n_owned < 64) owned[n_owned++] = out_h;
                    store_named(nbufs, &n_named, 32, f[3], out_h);
                    last_h = out_h;
                }
            } else if (strcmp(f[0], "OFF") == 0 && nf >= 5) {
                int64_t in_h = find_named(nbufs, n_named, f[1], layer_h, sa_h, last_h);
                int dx = (int)round(atof(f[2]));
                int dy = (int)round(atof(f[3]));
                ArcaPixelBuf *ib = arca_raster_get_buf(in_h);
                int64_t out_h = arca_raster_alloc_buf(w, h);
                ArcaPixelBuf *ob = arca_raster_get_buf(out_h);
                if (ib && ob) {
                    for (int py = 0; py < h; py++) {
                        int sy = py - dy;
                        if (sy < 0 || sy >= h) continue;
                        const uint8_t *srow = ib->pixels + (size_t)sy * (size_t)w * 4;
                        uint8_t *drow = ob->pixels + (size_t)py * (size_t)w * 4;
                        for (int px = 0; px < w; px++) {
                            int sx = px - dx;
                            if (sx < 0 || sx >= w) continue;
                            memcpy(drow + px * 4, srow + sx * 4, 4);
                        }
                    }
                    if (n_owned < 64) owned[n_owned++] = out_h;
                    store_named(nbufs, &n_named, 32, f[4], out_h);
                    last_h = out_h;
                }
            } else if (strcmp(f[0], "COMP") == 0 && nf >= 9) {
                int64_t h1 = find_named(nbufs, n_named, f[1], layer_h, sa_h, last_h);
                int64_t h2 = find_named(nbufs, n_named, f[2], layer_h, sa_h, last_h);
                ArcaPixelBuf *b1 = arca_raster_get_buf(h1);
                ArcaPixelBuf *b2 = arca_raster_get_buf(h2);
                int64_t out_h = arca_raster_alloc_buf(w, h);
                ArcaPixelBuf *ob = arca_raster_get_buf(out_h);
                if (b1 && b2 && ob) {
                    double k1 = atof(f[4]), k2 = atof(f[5]), k3 = atof(f[6]), k4 = atof(f[7]);
                    int is_in = (strcmp(f[3], "in") == 0);
                    int is_out = (strcmp(f[3], "out") == 0);
                    int is_arith = (strcmp(f[3], "arithmetic") == 0);
                    const uint8_t *p1 = b1->pixels, *p2 = b2->pixels;
                    uint8_t *dp = ob->pixels;
                    for (size_t i = 0; i < npix; i++) {
                        double r1 = p1[i*4+0]*(1.0/255.0), g1 = p1[i*4+1]*(1.0/255.0), bl1 = p1[i*4+2]*(1.0/255.0), a1 = p1[i*4+3]*(1.0/255.0);
                        double r2 = p2[i*4+0]*(1.0/255.0), g2 = p2[i*4+1]*(1.0/255.0), bl2 = p2[i*4+2]*(1.0/255.0), a2 = p2[i*4+3]*(1.0/255.0);
                        if (is_in) {
                            dp[i*4+0] = p1[i*4+0];
                            dp[i*4+1] = p1[i*4+1];
                            dp[i*4+2] = p1[i*4+2];
                            dp[i*4+3] = cl_u8(a1 * a2 * 255.0);
                        } else if (is_out) {
                            dp[i*4+0] = p1[i*4+0];
                            dp[i*4+1] = p1[i*4+1];
                            dp[i*4+2] = p1[i*4+2];
                            dp[i*4+3] = cl_u8(a1 * (1.0 - a2) * 255.0);
                        } else if (is_arith) {
                            /* Premultiplied arithmetic per SVG spec, converted back to straight */
                            double pr1=r1*a1, pg1=g1*a1, pb1=bl1*a1;
                            double pr2=r2*a2, pg2=g2*a2, pb2=bl2*a2;
                            double oa = k1*a1*a2 + k2*a1 + k3*a2 + k4;
                            if (oa < 0.0) oa = 0.0; else if (oa > 1.0) oa = 1.0;
                            double orp = k1*pr1*pr2 + k2*pr1 + k3*pr2 + k4;
                            double ogp = k1*pg1*pg2 + k2*pg1 + k3*pg2 + k4;
                            double obp = k1*pb1*pb2 + k2*pb1 + k3*pb2 + k4;
                            double inv = oa > 1e-4 ? (1.0 / oa) : 0.0;
                            dp[i*4+0] = cl_u8(orp * inv * 255.0);
                            dp[i*4+1] = cl_u8(ogp * inv * 255.0);
                            dp[i*4+2] = cl_u8(obp * inv * 255.0);
                            dp[i*4+3] = cl_u8(oa * 255.0);
                        } else {
                            /* Porter-Duff source-over */
                            double oa = a1 + a2 * (1.0 - a1);
                            if (oa > 1e-5) {
                                double rr = (r1*a1 + r2*a2*(1.0 - a1)) / oa;
                                double gg = (g1*a1 + g2*a2*(1.0 - a1)) / oa;
                                double bb = (bl1*a1 + bl2*a2*(1.0 - a1)) / oa;
                                dp[i*4+0] = cl_u8(rr * 255.0);
                                dp[i*4+1] = cl_u8(gg * 255.0);
                                dp[i*4+2] = cl_u8(bb * 255.0);
                                dp[i*4+3] = cl_u8(oa * 255.0);
                            }
                        }
                    }
                    if (n_owned < 64) owned[n_owned++] = out_h;
                    store_named(nbufs, &n_named, 32, f[8], out_h);
                    last_h = out_h;
                }
            } else if (strcmp(f[0], "MERGE") == 0 && nf >= 3) {
                int64_t out_h = arca_raster_alloc_buf(w, h);
                ArcaPixelBuf *ob = arca_raster_get_buf(out_h);
                if (ob) {
                    char *list = f[1];
                    char *tok = list;
                    while (tok && *tok) {
                        char *cm = strchr(tok, ',');
                        if (cm) *cm = '\0';
                        int64_t ih = find_named(nbufs, n_named, tok, layer_h, sa_h, last_h);
                        ArcaPixelBuf *ib = arca_raster_get_buf(ih);
                        if (ib) {
                            const uint8_t *sp = ib->pixels;
                            uint8_t *dp = ob->pixels;
                            for (size_t i = 0; i < npix; i++) {
                                double a1 = sp[i*4+3]*(1.0/255.0);
                                if (a1 <= 1e-5) continue;
                                double a2 = dp[i*4+3]*(1.0/255.0);
                                double oa = a1 + a2*(1.0 - a1);
                                if (oa > 1e-5) {
                                    dp[i*4+0] = cl_u8(((sp[i*4+0]*a1 + dp[i*4+0]*a2*(1.0 - a1)) / oa));
                                    dp[i*4+1] = cl_u8(((sp[i*4+1]*a1 + dp[i*4+1]*a2*(1.0 - a1)) / oa));
                                    dp[i*4+2] = cl_u8(((sp[i*4+2]*a1 + dp[i*4+2]*a2*(1.0 - a1)) / oa));
                                    dp[i*4+3] = cl_u8(oa * 255.0);
                                }
                            }
                        }
                        tok = cm ? cm + 1 : NULL;
                    }
                    if (n_owned < 64) owned[n_owned++] = out_h;
                    store_named(nbufs, &n_named, 32, f[2], out_h);
                    last_h = out_h;
                }
            } else if (strcmp(f[0], "TURB") == 0 && nf >= 7) {
                double bfx = atof(f[1]), bfy = atof(f[2]);
                int oct = atoi(f[3]), seed = atoi(f[4]);
                int is_frac = (strcmp(f[5], "fractalnoise") == 0);
                int64_t out_h = exec_turbulence(w, h, bfx, bfy, oct, seed, is_frac);
                if (out_h > 0) {
                    if (n_owned < 64) owned[n_owned++] = out_h;
                    store_named(nbufs, &n_named, 32, f[6], out_h);
                    last_h = out_h;
                }
            } else if (strcmp(f[0], "DISP") == 0 && nf >= 7) {
                int64_t h1 = find_named(nbufs, n_named, f[1], layer_h, sa_h, last_h);
                int64_t h2 = find_named(nbufs, n_named, f[2], layer_h, sa_h, last_h);
                double scale = atof(f[3]);
                int xc = (f[4][0]=='G')?1:((f[4][0]=='B')?2:((f[4][0]=='A')?3:0));
                int yc = (f[5][0]=='G')?1:((f[5][0]=='B')?2:((f[5][0]=='A')?3:0));
                ArcaPixelBuf *b1 = arca_raster_get_buf(h1);
                ArcaPixelBuf *b2 = arca_raster_get_buf(h2);
                int64_t out_h = arca_raster_alloc_buf(w, h);
                ArcaPixelBuf *ob = arca_raster_get_buf(out_h);
                if (b1 && b2 && ob) {
                    if (fabs(scale) < 0.1) {
                        memcpy(ob->pixels, b1->pixels, npix * 4);
                    } else {
                        for (int py = 0; py < h; py++) {
                            for (int px = 0; px < w; px++) {
                                size_t idx = ((size_t)py * (size_t)w + (size_t)px) * 4;
                                double dx = ((double)b2->pixels[idx + xc] / 255.0 - 0.5) * scale;
                                double dy = ((double)b2->pixels[idx + yc] / 255.0 - 0.5) * scale;
                                int sx = cl_i((int)round((double)px + dx), 0, w - 1);
                                int sy = cl_i((int)round((double)py + dy), 0, h - 1);
                                memcpy(ob->pixels + idx, b1->pixels + ((size_t)sy * (size_t)w + (size_t)sx) * 4, 4);
                            }
                        }
                    }
                    if (n_owned < 64) owned[n_owned++] = out_h;
                    store_named(nbufs, &n_named, 32, f[6], out_h);
                    last_h = out_h;
                }
            }
        }
    }

    if (last_h > 0) {
        ArcaPixelBuf *lb_out = arca_raster_get_buf(last_h);
        if (lb_out && arca_skia_active()) {
            /* Ensure C-composited filter result is uploaded to Skia destination via blit */
            arca_skia_buf_destroy(last_h);
        }
        arca_raster_blit(fr.dst_h, last_h, (double)fr.rx, (double)fr.ry, (double)fr.rw, (double)fr.rh, 1.0, 0);
    }

    for (int i = 0; i < n_owned; i++) arca_raster_destroy(owned[i]);
    arca_raster_destroy(layer_h);
    return fr.dst_h;
}
