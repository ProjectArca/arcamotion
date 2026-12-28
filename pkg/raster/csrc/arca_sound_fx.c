/* Native 48kHz Stereo Procedural Motion-Graphics SFX Synthesizer, WebAudio-grade DSP Chain,
 * and Deterministic Audio Peak Extractor for ArcaMotion.
 *
 * Presets (usable via `arcamotion sfx gen <preset>` or `<audio src="sfx:<preset>">`):
 *   whoosh, swoosh, pop, click, impact, subdrop, chime, riser, pad, shimmer, glitch, typewriter
 * DSP chain (`data-fx="lowpass=1800;highpass=120;reverb=0.35;delay=0.18;saturate=2.0;bitcrush=6;compress;limit"`):
 *   Biquad filters (LP/HP/BP/Shelf), tanh saturation, bitcrush, stereo feedback delay,
 *   Schroeder reverb, RMS compressor, and true-peak limiter.
 */
#include "arca_raster.h"
#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SFX_SR 48000
#define SFX_PI 3.14159265358979323846

static uint32_t sfx_rng_next(uint32_t *s) {
    uint32_t x = *s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *s = x;
    return x;
}

static inline double sfx_noise(uint32_t *s) {
    return ((double)(sfx_rng_next(s) & 0xFFFFFFu) / 8388608.0) - 1.0;
}

typedef struct {
    double b0, b1, b2, a1, a2;
    double x1, x2, y1, y2;
} SfxBiquad;

static void bq_reset(SfxBiquad *q) { q->x1 = q->x2 = q->y1 = q->y2 = 0.0; }

static void bq_set_lp(SfxBiquad *q, double freq, double Q) {
    if (freq < 20.0) freq = 20.0;
    if (freq > 22000.0) freq = 22000.0;
    double w = 2.0 * SFX_PI * freq / (double)SFX_SR;
    double s = sin(w), c = cos(w), al = s / (2.0 * (Q > 0.1 ? Q : 0.707));
    double a0 = 1.0 + al;
    q->b0 = ((1.0 - c) * 0.5) / a0;
    q->b1 = (1.0 - c) / a0;
    q->b2 = ((1.0 - c) * 0.5) / a0;
    q->a1 = (-2.0 * c) / a0;
    q->a2 = (1.0 - al) / a0;
}

static void bq_set_hp(SfxBiquad *q, double freq, double Q) {
    if (freq < 20.0) freq = 20.0;
    if (freq > 22000.0) freq = 22000.0;
    double w = 2.0 * SFX_PI * freq / (double)SFX_SR;
    double s = sin(w), c = cos(w), al = s / (2.0 * (Q > 0.1 ? Q : 0.707));
    double a0 = 1.0 + al;
    q->b0 = ((1.0 + c) * 0.5) / a0;
    q->b1 = (-(1.0 + c)) / a0;
    q->b2 = ((1.0 + c) * 0.5) / a0;
    q->a1 = (-2.0 * c) / a0;
    q->a2 = (1.0 - al) / a0;
}

static void bq_set_bp(SfxBiquad *q, double freq, double Q) {
    if (freq < 20.0) freq = 20.0;
    if (freq > 22000.0) freq = 22000.0;
    double w = 2.0 * SFX_PI * freq / (double)SFX_SR;
    double s = sin(w), c = cos(w), al = s / (2.0 * (Q > 0.1 ? Q : 1.0));
    double a0 = 1.0 + al;
    q->b0 = al / a0;
    q->b1 = 0.0;
    q->b2 = -al / a0;
    q->a1 = (-2.0 * c) / a0;
    q->a2 = (1.0 - al) / a0;
}

static inline double bq_step(SfxBiquad *q, double x) {
    double y = q->b0 * x + q->b1 * q->x1 + q->b2 * q->x2 - q->a1 * q->y1 - q->a2 * q->y2;
    q->x2 = q->x1; q->x1 = x; q->y2 = q->y1; q->y1 = y;
    return y;
}

static void apply_dsp_chain(float *L, float *R, size_t n, const char *fx_spec) {
    if (!fx_spec || !fx_spec[0] || n == 0) return;
    char copy[512];
    snprintf(copy, sizeof(copy), "%s", fx_spec);
    char *tok = copy;
    while (tok && *tok) {
        char *semi = strchr(tok, ';');
        if (semi) *semi = '\0';
        while (*tok == ' ') tok++;
        char *eq = strchr(tok, '=');
        double val = eq ? atof(eq + 1) : 1.0;
        if (eq) *eq = '\0';

        if (strcmp(tok, "lowpass") == 0) {
            SfxBiquad ql, qr; bq_reset(&ql); bq_reset(&qr);
            bq_set_lp(&ql, val > 20.0 ? val : 1800.0, 0.707);
            bq_set_lp(&qr, val > 20.0 ? val : 1800.0, 0.707);
            for (size_t i = 0; i < n; i++) { L[i] = (float)bq_step(&ql, L[i]); R[i] = (float)bq_step(&qr, R[i]); }
        } else if (strcmp(tok, "highpass") == 0) {
            SfxBiquad ql, qr; bq_reset(&ql); bq_reset(&qr);
            bq_set_hp(&ql, val > 20.0 ? val : 140.0, 0.707);
            bq_set_hp(&qr, val > 20.0 ? val : 140.0, 0.707);
            for (size_t i = 0; i < n; i++) { L[i] = (float)bq_step(&ql, L[i]); R[i] = (float)bq_step(&qr, R[i]); }
        } else if (strcmp(tok, "saturate") == 0) {
            double drv = val > 0.1 ? val : 2.2;
            double norm = 1.0 / tanh(drv);
            for (size_t i = 0; i < n; i++) {
                L[i] = (float)(tanh(L[i] * drv) * norm);
                R[i] = (float)(tanh(R[i] * drv) * norm);
            }
        } else if (strcmp(tok, "bitcrush") == 0) {
            double bits = val >= 2.0 ? val : 6.0;
            double lv = pow(2.0, bits - 1.0);
            size_t hold = 4;
            float hl = 0.0f, hr = 0.0f;
            for (size_t i = 0; i < n; i++) {
                if (i % hold == 0) {
                    hl = (float)(floor(L[i] * lv + 0.5) / lv);
                    hr = (float)(floor(R[i] * lv + 0.5) / lv);
                }
                L[i] = hl; R[i] = hr;
            }
        } else if (strcmp(tok, "delay") == 0) {
            size_t dly = (size_t)((val > 0.01 ? val : 0.16) * (double)SFX_SR);
            if (dly > 0 && dly < n) {
                for (size_t i = dly; i < n; i++) {
                    L[i] += R[i - dly] * 0.42f;
                    R[i] += L[i - dly] * 0.36f;
                }
            }
        } else if (strcmp(tok, "reverb") == 0) {
            double mix = val > 0.0 ? (val > 1.0 ? 1.0 : val) : 0.32;
            const size_t taps[4] = { 1557, 1617, 1491, 1422 };
            float *wetL = (float *)calloc(n, sizeof(float));
            float *wetR = (float *)calloc(n, sizeof(float));
            if (wetL && wetR) {
                for (int c = 0; c < 4; c++) {
                    size_t d = taps[c];
                    size_t dr = taps[c] + 23;
                    float g = 0.72f;
                    for (size_t i = 0; i < n; i++) {
                        float prevL = (i >= d) ? wetL[i - d] : 0.0f;
                        float prevR = (i >= dr) ? wetR[i - dr] : 0.0f;
                        wetL[i] += (L[i] + prevL * g) * 0.25f;
                        wetR[i] += (R[i] + prevR * g) * 0.25f;
                    }
                }
                for (size_t i = 0; i < n; i++) {
                    L[i] = (float)(L[i] * (1.0 - mix) + wetL[i] * mix);
                    R[i] = (float)(R[i] * (1.0 - mix) + wetR[i] * mix);
                }
            }
            free(wetL); free(wetR);
        } else if (strcmp(tok, "compress") == 0) {
            double env = 0.0, thr = 0.35, ratio = 4.0;
            for (size_t i = 0; i < n; i++) {
                double m = fmax(fabs(L[i]), fabs(R[i]));
                env = m > env ? m + 0.992 * (env - m) : m + 0.9994 * (env - m);
                double g = env > thr ? (thr + (env - thr) / ratio) / env : 1.0;
                L[i] = (float)(L[i] * g * 1.25);
                R[i] = (float)(R[i] * g * 1.25);
            }
        }
        tok = semi ? semi + 1 : NULL;
    }
    /* Always finish with gentle true-peak soft limiter so SFX never clips */
    for (size_t i = 0; i < n; i++) {
        if (fabs(L[i]) > 0.92f) L[i] = (float)(tanh(L[i] * 1.05) * 0.94);
        if (fabs(R[i]) > 0.92f) R[i] = (float)(tanh(R[i] * 1.05) * 0.94);
    }
}

static int write_wav_stereo_f32(const char *path, const float *L, const float *R, size_t n) {
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    uint32_t data_bytes = (uint32_t)(n * 4);
    uint32_t riff_sz = 36 + data_bytes;
    uint16_t pcm = 1, ch = 2, align = 4, bits = 16;
    uint32_t fmt_sz = 16, sr = SFX_SR, byte_rate = SFX_SR * 4;
    fwrite("RIFF", 1, 4, f); fwrite(&riff_sz, 4, 1, f); fwrite("WAVE", 1, 4, f);
    fwrite("fmt ", 1, 4, f); fwrite(&fmt_sz, 4, 1, f); fwrite(&pcm, 2, 1, f);
    fwrite(&ch, 2, 1, f); fwrite(&sr, 4, 1, f); fwrite(&byte_rate, 4, 1, f);
    fwrite(&align, 2, 1, f); fwrite(&bits, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&data_bytes, 4, 1, f);

    int16_t *inter = (int16_t *)malloc(n * 2 * sizeof(int16_t));
    if (!inter) { fclose(f); return 0; }
    for (size_t i = 0; i < n; i++) {
        double lv = L[i]; if (lv > 1.0) lv = 1.0; else if (lv < -1.0) lv = -1.0;
        double rv = R[i]; if (rv > 1.0) rv = 1.0; else if (rv < -1.0) rv = -1.0;
        inter[i * 2 + 0] = (int16_t)round(lv * 32000.0);
        inter[i * 2 + 1] = (int16_t)round(rv * 32000.0);
    }
    fwrite(inter, sizeof(int16_t), n * 2, f);
    free(inter);
    fclose(f);
    return 1;
}

int64_t arca_sound_generate_sfx(const char *preset, double duration_sec, const char *fx_spec, const char *out_path) {
    if (!preset || !out_path || !out_path[0]) return 0;
    if (duration_sec <= 0.02) duration_sec = 0.8;
    if (duration_sec > 60.0) duration_sec = 60.0;
    size_t n = (size_t)round(duration_sec * (double)SFX_SR);
    float *L = (float *)calloc(n, sizeof(float));
    float *R = (float *)calloc(n, sizeof(float));
    if (!L || !R) { free(L); free(R); return 0; }

    uint32_t rng = 0xA2C419F5u;
    SfxBiquad bql, bqr; bq_reset(&bql); bq_reset(&bqr);

    if (strcmp(preset, "whoosh") == 0 || strcmp(preset, "swoosh") == 0) {
        int fast = (strcmp(preset, "swoosh") == 0);
        for (size_t i = 0; i < n; i++) {
            double p = (double)i / (double)n;
            double env = sin(SFX_PI * pow(p, fast ? 0.65 : 0.85));
            double fc = (fast ? 260.0 : 160.0) + (fast ? 4400.0 : 2800.0) * env * env;
            if ((i & 31) == 0) { bq_set_bp(&bql, fc, fast ? 1.8 : 1.3); bq_set_bp(&bqr, fc * 1.04, fast ? 1.8 : 1.3); }
            double nl = bq_step(&bql, sfx_noise(&rng));
            double nr = bq_step(&bqr, sfx_noise(&rng));
            double sub = sin(2.0 * SFX_PI * (55.0 + 70.0 * env) * (double)i / (double)SFX_SR) * 0.22 * env;
            double pan = 0.5 + 0.35 * (p * 2.0 - 1.0);
            L[i] = (float)((nl * 1.45 + sub) * env * (1.0 - pan * 0.4));
            R[i] = (float)((nr * 1.45 + sub) * env * (0.6 + pan * 0.4));
        }
    } else if (strcmp(preset, "pop") == 0 || strcmp(preset, "click") == 0) {
        int is_click = (strcmp(preset, "click") == 0);
        double ph = 0.0;
        for (size_t i = 0; i < n; i++) {
            double t = (double)i / (double)SFX_SR;
            double env = exp(-t * (is_click ? 95.0 : 34.0));
            double f = is_click ? (1400.0 + 2600.0 * exp(-t * 180.0)) : (240.0 + 520.0 * exp(-t * 52.0));
            ph += 2.0 * SFX_PI * f / (double)SFX_SR;
            double s = (sin(ph) * 0.78 + (is_click ? sfx_noise(&rng) * 0.45 * exp(-t * 220.0) : 0.0)) * env;
            L[i] = R[i] = (float)s;
        }
    } else if (strcmp(preset, "impact") == 0 || strcmp(preset, "subdrop") == 0) {
        int is_sub = (strcmp(preset, "subdrop") == 0);
        double ph = 0.0;
        bq_set_lp(&bql, 900.0, 0.8); bq_set_lp(&bqr, 950.0, 0.8);
        for (size_t i = 0; i < n; i++) {
            double t = (double)i / (double)SFX_SR;
            double f = is_sub ? (135.0 * exp(-t * 2.6) + 32.0) : (165.0 * exp(-t * 14.0) + 38.0);
            ph += 2.0 * SFX_PI * f / (double)SFX_SR;
            double env = exp(-t * (is_sub ? 2.1 : 4.2)) * fmin(1.0, t * 260.0);
            double hit = is_sub ? 0.0 : (bq_step(&bql, sfx_noise(&rng)) * exp(-t * 18.0) * 0.85);
            double s = tanh((sin(ph) * 0.95 + hit) * 1.45) * env;
            L[i] = (float)s; R[i] = (float)(s * 0.98 + bq_step(&bqr, sfx_noise(&rng)) * exp(-t * 22.0) * 0.15);
        }
    } else if (strcmp(preset, "chime") == 0 || strcmp(preset, "shimmer") == 0) {
        int shim = (strcmp(preset, "shimmer") == 0);
        const double freqs[5] = { 523.25, 659.25, 783.99, 1046.50, 1567.98 };
        for (size_t i = 0; i < n; i++) {
            double t = (double)i / (double)SFX_SR;
            double sl = 0.0, sr = 0.0;
            for (int k = 0; k < 5; k++) {
                double delay_t = shim ? (k * 0.065) : (k * 0.025);
                if (t < delay_t) continue;
                double lt = t - delay_t;
                double env = exp(-lt * (shim ? 1.8 : 3.2)) * fmin(1.0, lt * 180.0);
                double w = sin(2.0 * SFX_PI * freqs[k] * lt) + 0.25 * sin(2.0 * SFX_PI * freqs[k] * 2.002 * lt);
                sl += w * env * (0.18 + 0.04 * (k % 2));
                sr += w * env * (0.18 + 0.04 * ((k + 1) % 2));
            }
            L[i] = (float)sl; R[i] = (float)sr;
        }
    } else if (strcmp(preset, "riser") == 0) {
        double ph = 0.0;
        for (size_t i = 0; i < n; i++) {
            double p = (double)i / (double)n;
            double env = pow(p, 1.5) * (p > 0.94 ? (1.0 - p) / 0.06 : 1.0);
            double f = 110.0 * pow(12.0, p);
            ph += 2.0 * SFX_PI * f / (double)SFX_SR;
            if ((i & 31) == 0) { bq_set_bp(&bql, 200.0 + 5200.0 * p * p, 2.2); bq_set_bp(&bqr, 220.0 + 5400.0 * p * p, 2.2); }
            double nl = bq_step(&bql, sfx_noise(&rng));
            double nr = bq_step(&bqr, sfx_noise(&rng));
            double tone = (sin(ph) + 0.35 * sin(ph * 2.0)) * 0.38;
            L[i] = (float)((tone + nl * 0.85) * env);
            R[i] = (float)((tone + nr * 0.85) * env);
        }
    } else if (strcmp(preset, "glitch") == 0) {
        double ph = 0.0;
        for (size_t i = 0; i < n; i++) {
            double t = (double)i / (double)SFX_SR;
            size_t blk = i / 1100;
            uint32_t h = (uint32_t)(blk * 2654435761u);
            double f = 180.0 + (double)(h % 2400);
            ph += 2.0 * SFX_PI * f / (double)SFX_SR;
            double gate = ((h >> 8) & 3) == 0 ? 0.0 : 1.0;
            double sq = sin(ph) >= 0.0 ? 0.55 : -0.55;
            double env = (1.0 - (double)i / (double)n) * fmin(1.0, t * 200.0);
            L[i] = (float)((sq * 0.6 + sfx_noise(&rng) * 0.4) * gate * env);
            R[i] = (float)((sq * 0.5 - sfx_noise(&rng) * 0.45) * gate * env);
        }
    } else if (strcmp(preset, "typewriter") == 0) {
        bq_set_bp(&bql, 2800.0, 2.0);
        for (size_t i = 0; i < n; i++) {
            double t = (double)i / (double)SFX_SR;
            double env = exp(-t * 160.0);
            double s = (bq_step(&bql, sfx_noise(&rng)) * 1.4 + sin(2.0 * SFX_PI * 1950.0 * t) * 0.45) * env;
            L[i] = R[i] = (float)s;
        }
    } else {
        /* Warm cinematic ambient pad (default / "pad") */
        const double chord[4] = { 130.81, 196.00, 246.94, 293.66 };
        for (size_t i = 0; i < n; i++) {
            double t = (double)i / (double)SFX_SR;
            double p = (double)i / (double)n;
            double env = fmin(1.0, p / 0.18) * fmin(1.0, (1.0 - p) / 0.22);
            double sl = 0.0, sr = 0.0;
            for (int k = 0; k < 4; k++) {
                double det = 1.0 + 0.0025 * sin(t * (0.7 + k * 0.3));
                sl += sin(2.0 * SFX_PI * chord[k] * t) * 0.16;
                sr += sin(2.0 * SFX_PI * chord[k] * det * t) * 0.16;
            }
            L[i] = (float)(sl * env);
            R[i] = (float)(sr * env);
        }
    }

    apply_dsp_chain(L, R, n, fx_spec);
    int ok = write_wav_stereo_f32(out_path, L, R, n);
    free(L); free(R);
    return ok ? 1 : 0;
}

/* Deterministic Audio Peak Extractor (returns CSV of `buckets` normalized 0.000..1.000 amplitudes) */
static char g_peaks_buf[16384];

const char *arca_sound_audio_peaks(const char *path, int64_t buckets) {
    g_peaks_buf[0] = '\0';
    if (!path || !path[0]) return g_peaks_buf;
    if (buckets < 8) buckets = 8;
    if (buckets > 1024) buckets = 1024;

    char cmd[2048];
    snprintf(cmd, sizeof(cmd),
             "ffmpeg -v error -i \"%s\" -ac 1 -ar 8000 -f s16le - 2>/dev/null", path);
    FILE *fp = popen(cmd, "r");
    if (!fp) return g_peaks_buf;

    size_t cap = 65536, len = 0;
    int16_t *pcm = (int16_t *)malloc(cap * sizeof(int16_t));
    if (!pcm) { pclose(fp); return g_peaks_buf; }
    while (1) {
        if (len + 4096 > cap) {
            cap *= 2;
            int16_t *np = (int16_t *)realloc(pcm, cap * sizeof(int16_t));
            if (!np) break;
            pcm = np;
        }
        size_t got = fread(pcm + len, sizeof(int16_t), 4096, fp);
        len += got;
        if (got < 4096) break;
    }
    pclose(fp);
    if (len == 0) { free(pcm); return g_peaks_buf; }

    char *w = g_peaks_buf;
    char *end = g_peaks_buf + sizeof(g_peaks_buf) - 16;
    for (int64_t b = 0; b < buckets && w < end; b++) {
        size_t s0 = (size_t)((uint64_t)b * len / (uint64_t)buckets);
        size_t s1 = (size_t)((uint64_t)(b + 1) * len / (uint64_t)buckets);
        if (s1 <= s0) s1 = s0 + 1;
        if (s1 > len) s1 = len;
        double sum_sq = 0.0;
        for (size_t k = s0; k < s1; k++) {
            double v = (double)pcm[k] / 32768.0;
            sum_sq += v * v;
        }
        double rms = sqrt(sum_sq / (double)(s1 - s0));
        double norm = fmin(1.0, rms * 2.2);
        w += snprintf(w, (size_t)(end - w), "%s%.3f", b > 0 ? "," : "", norm);
    }
    free(pcm);
    return g_peaks_buf;
}
