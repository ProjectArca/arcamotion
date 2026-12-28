/* Pure-C CSS 3D Perspective Projective Layer Compositor for ArcaMotion.
 * Renders 3D-transformed elements (perspective, rotateX/Y/Z, translateZ, backface-visibility)
 * via exact 4x4 projection and 3x3 inverse projective homography bilinear sampling.
 */
#include "arca_raster.h"
#include "arca_skia.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern void arca_raster_destroy(int64_t h);
extern void arca_raster_translate(int64_t h, double tx, double ty);

typedef struct {
    int64_t dst_h;
    int64_t layer_h;
    double bx, by, bw, bh;
    int pad;
} Layer3DFrame;

#define MAX_3D_STACK 16
static Layer3DFrame g_3d_stack[MAX_3D_STACK];
static int g_3d_depth = 0;

static inline int cl_i3(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

int64_t arca_raster_layer3d_begin(int64_t dst_h, double x, double y, double w, double h) {
    if (g_3d_depth >= MAX_3D_STACK || w <= 0.5 || h <= 0.5) return 0;
    int pad = 4;
    int lw = (int)ceil(w) + pad * 2;
    int lh = (int)ceil(h) + pad * 2;
    if (lw > 4096) lw = 4096;
    if (lh > 4096) lh = 4096;
    int64_t buf_h = arca_raster_alloc_buf(lw, lh);
    if (buf_h <= 0) return 0;
    arca_raster_translate(buf_h, (double)pad - x, (double)pad - y);

    Layer3DFrame *fr = &g_3d_stack[g_3d_depth++];
    fr->dst_h = dst_h;
    fr->layer_h = buf_h;
    fr->bx = x; fr->by = y; fr->bw = w; fr->bh = h;
    fr->pad = pad;
    return buf_h;
}

static void proj_corner(double lx, double ly, double ox, double oy,
                        double tx, double ty, double tz,
                        double rx, double ry, double rz,
                        double sx, double sy,
                        double persp, double px, double py,
                        double *out_x, double *out_y) {
    double x = (lx - ox) * sx;
    double y = (ly - oy) * sy;
    double z = 0.0;
    /* Rotate X */
    if (fabs(rx) > 1e-6) {
        double c = cos(rx), s = sin(rx);
        double ny = y * c - z * s;
        double nz = y * s + z * c;
        y = ny; z = nz;
    }
    /* Rotate Y */
    if (fabs(ry) > 1e-6) {
        double c = cos(ry), s = sin(ry);
        double nx = x * c + z * s;
        double nz = -x * s + z * c;
        x = nx; z = nz;
    }
    /* Rotate Z */
    if (fabs(rz) > 1e-6) {
        double c = cos(rz), s = sin(rz);
        double nx = x * c - y * s;
        double ny = x * s + y * c;
        x = nx; y = ny;
    }
    x += ox + tx;
    y += oy + ty;
    z += tz;
    if (persp > 1.0) {
        double denom = persp - z;
        if (denom < 10.0) denom = 10.0;
        double k = persp / denom;
        *out_x = px + (x - px) * k;
        *out_y = py + (y - py) * k;
    } else {
        *out_x = x;
        *out_y = y;
    }
}

/* Compute 3x3 projective homography mapping unit square [0,1]^2 -> quad (x0..x3, y0..y3), then invert it */
static int compute_inv_homography(double x0, double y0, double x1, double y1,
                                  double x2, double y2, double x3, double y3,
                                  double inv[9]) {
    double dx1 = x1 - x2, dy1 = y1 - y2;
    double dx2 = x3 - x2, dy2 = y3 - y2;
    double sx = x0 - x1 + x2 - x3;
    double sy = y0 - y1 + y2 - y3;
    double det = dx1 * dy2 - dy1 * dx2;
    if (fabs(det) < 1e-8) return 0;
    double g = (sx * dy2 - sy * dx2) / det;
    double h = (dx1 * sy - dy1 * sx) / det;
    double a = x1 - x0 + g * x1;
    double b = x3 - x0 + h * x3;
    double c = x0;
    double d = y1 - y0 + g * y1;
    double e = y3 - y0 + h * y3;
    double f = y0;
    /* Forward M = [[a,b,c],[d,e,f],[g,h,1]]; adjugate gives exact inverse up to scale */
    inv[0] = e - f * h;
    inv[1] = c * h - b;
    inv[2] = b * f - c * e;
    inv[3] = f * g - d;
    inv[4] = a - c * g;
    inv[5] = c * d - a * f;
    inv[6] = d * h - e * g;
    inv[7] = b * g - a * h;
    inv[8] = a * e - b * d;
    return 1;
}

int64_t arca_raster_layer3d_end(int64_t layer_h, double persp, double px, double py,
                                double ox, double oy, double tx, double ty, double tz,
                                double rx_rad, double ry_rad, double rz_rad,
                                double sx, double sy, int64_t hide_backface) {
    if (g_3d_depth <= 0) return 0;
    Layer3DFrame fr = g_3d_stack[--g_3d_depth];
    ArcaPixelBuf *dst = arca_raster_get_buf(fr.dst_h);
    ArcaPixelBuf *src = arca_raster_get_buf(layer_h);
    if (!dst || !src) { arca_raster_destroy(layer_h); return fr.dst_h; }
    arca_skia_sync_buf(fr.dst_h, dst->pixels, dst->width, dst->height);
    arca_skia_sync_buf(layer_h, src->pixels, src->width, src->height);

    double x0, y0, x1, y1, x2, y2, x3, y3;
    proj_corner(fr.bx, fr.by, ox, oy, tx, ty, tz, rx_rad, ry_rad, rz_rad, sx, sy, persp, px, py, &x0, &y0);
    proj_corner(fr.bx + fr.bw, fr.by, ox, oy, tx, ty, tz, rx_rad, ry_rad, rz_rad, sx, sy, persp, px, py, &x1, &y1);
    proj_corner(fr.bx + fr.bw, fr.by + fr.bh, ox, oy, tx, ty, tz, rx_rad, ry_rad, rz_rad, sx, sy, persp, px, py, &x2, &y2);
    proj_corner(fr.bx, fr.by + fr.bh, ox, oy, tx, ty, tz, rx_rad, ry_rad, rz_rad, sx, sy, persp, px, py, &x3, &y3);

    /* Apply destination affine state */
    double ax0 = dst->state.a * x0 + dst->state.c * y0 + dst->state.tx;
    double ay0 = dst->state.b * x0 + dst->state.d * y0 + dst->state.ty;
    double ax1 = dst->state.a * x1 + dst->state.c * y1 + dst->state.tx;
    double ay1 = dst->state.b * x1 + dst->state.d * y1 + dst->state.ty;
    double ax2 = dst->state.a * x2 + dst->state.c * y2 + dst->state.tx;
    double ay2 = dst->state.b * x2 + dst->state.d * y2 + dst->state.ty;
    double ax3 = dst->state.a * x3 + dst->state.c * y3 + dst->state.tx;
    double ay3 = dst->state.b * x3 + dst->state.d * y3 + dst->state.ty;

    /* Backface cull */
    double area = (ax1 - ax0) * (ay2 - ay0) - (ay1 - ay0) * (ax2 - ax0);
    if (hide_backface && area < 0.0) {
        arca_raster_destroy(layer_h);
        return fr.dst_h;
    }

    double inv[9];
    if (!compute_inv_homography(ax0, ay0, ax1, ay1, ax2, ay2, ax3, ay3, inv)) {
        arca_raster_destroy(layer_h);
        return fr.dst_h;
    }

    double minx = fmin(fmin(ax0, ax1), fmin(ax2, ax3));
    double maxx = fmax(fmax(ax0, ax1), fmax(ax2, ax3));
    double miny = fmin(fmin(ay0, ay1), fmin(ay2, ay3));
    double maxy = fmax(fmax(ay0, ay1), fmax(ay2, ay3));

    int ix0 = cl_i3((int)floor(minx), dst->state.clip_x0, dst->state.clip_x1);
    int iy0 = cl_i3((int)floor(miny), dst->state.clip_y0, dst->state.clip_y1);
    int ix1 = cl_i3((int)ceil(maxx), dst->state.clip_x0, dst->state.clip_x1);
    int iy1 = cl_i3((int)ceil(maxy), dst->state.clip_y0, dst->state.clip_y1);
    double eff_a = dst->state.alpha;

    for (int y = iy0; y < iy1; y++) {
        double fy = (double)y + 0.5;
        uint8_t *drow = dst->pixels + (size_t)y * (size_t)dst->width * 4;
        for (int x = ix0; x < ix1; x++) {
            double fx = (double)x + 0.5;
            double ww = inv[6] * fx + inv[7] * fy + inv[8];
            if (fabs(ww) < 1e-8) continue;
            double u = (inv[0] * fx + inv[1] * fy + inv[2]) / ww;
            double v = (inv[3] * fx + inv[4] * fy + inv[5]) / ww;
            if (u < 0.0 || u > 1.0 || v < 0.0 || v > 1.0) continue;

            double su = (double)fr.pad + u * fr.bw;
            double sv = (double)fr.pad + v * fr.bh;
            int sx0 = cl_i3((int)floor(su), 0, src->width - 1);
            int sy0 = cl_i3((int)floor(sv), 0, src->height - 1);
            int sx1 = cl_i3(sx0 + 1, 0, src->width - 1);
            int sy1 = cl_i3(sy0 + 1, 0, src->height - 1);
            double tx_f = su - floor(su), ty_f = sv - floor(sv);
            const uint8_t *p00 = src->pixels + ((size_t)sy0 * (size_t)src->width + (size_t)sx0) * 4;
            const uint8_t *p10 = src->pixels + ((size_t)sy0 * (size_t)src->width + (size_t)sx1) * 4;
            const uint8_t *p01 = src->pixels + ((size_t)sy1 * (size_t)src->width + (size_t)sx0) * 4;
            const uint8_t *p11 = src->pixels + ((size_t)sy1 * (size_t)src->width + (size_t)sx1) * 4;

            double w00 = (1.0 - tx_f) * (1.0 - ty_f);
            double w10 = tx_f * (1.0 - ty_f);
            double w01 = (1.0 - tx_f) * ty_f;
            double w11 = tx_f * ty_f;
            uint8_t sa = (uint8_t)round((p00[3]*w00 + p10[3]*w10 + p01[3]*w01 + p11[3]*w11) * eff_a);
            if (sa == 0) continue;
            uint8_t sr = (uint8_t)round(p00[0]*w00 + p10[0]*w10 + p01[0]*w01 + p11[0]*w11);
            uint8_t sg = (uint8_t)round(p00[1]*w00 + p10[1]*w10 + p01[1]*w01 + p11[1]*w11);
            uint8_t sb = (uint8_t)round(p00[2]*w00 + p10[2]*w10 + p01[2]*w01 + p11[2]*w11);
            uint8_t *dp = drow + (size_t)x * 4;
            if (sa == 255) {
                dp[0] = sr; dp[1] = sg; dp[2] = sb; dp[3] = 255;
            } else {
                uint32_t inv_a = 255 - sa;
                dp[0] = (uint8_t)((sr * sa + dp[0] * inv_a + 127) / 255);
                dp[1] = (uint8_t)((sg * sa + dp[1] * inv_a + 127) / 255);
                dp[2] = (uint8_t)((sb * sa + dp[2] * inv_a + 127) / 255);
                uint32_t oa = sa + (dp[3] * inv_a + 127) / 255;
                dp[3] = (uint8_t)(oa > 255 ? 255 : oa);
            }
        }
    }

    arca_skia_push_buf_pixels(fr.dst_h, dst->pixels, dst->width, dst->height);
    arca_raster_destroy(layer_h);
    return fr.dst_h;
}
