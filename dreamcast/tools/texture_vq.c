/* VQ encoder for still textures, compiled and used by pack_textures.py.
 *
 * Every 2x2 block of the picture and of its mipmaps becomes one of at most n entries of a code book with four
 * 16-bit texels each. The choice of the entry is the only loss besides the 16-bit colours, so the search is
 * thorough: the start covers all colours of the picture (farthest points first), then Lloyd rounds, in which
 * entries that save little error move to the blocks with the largest error, and at the end the assignment is
 * made with the colours as they are after rounding. */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define DIM 16
#define CODES 256

static int nearest(const float (*c)[CODES], int n, const float *p, float *dist) {
    float d[CODES] __attribute__((aligned(64)));
    memset(d, 0, sizeof d);
    for (int k = 0; k < DIM; k++) {
        float v = p[k];
        const float *q = c[k];
        for (int i = 0; i < CODES; i++) d[i] += (q[i] - v) * (q[i] - v);
    }
    int best = 0;
    for (int i = 1; i < n; i++) if (d[i] < d[best]) best = i;
    *dist = d[best];
    return best;
}

/* pts: count blocks of 16 numbers (4 texels, each r g b a, weighted by the caller), wt: weight of each block.
 * step: distance of two neighbouring values of each number after rounding, base: value of the first one.
 * book: n * 16 numbers, idx: count. Returns the summed error. */
double vq_encode(const float *pts, const float *wt, int count, int n, int rounds, const float *step, float *book, uint8_t *idx) {
    static float c[DIM][CODES] __attribute__((aligned(64)));
    float *far = malloc(count * sizeof *far);
    double total = 0;
    for (int k = 0; k < DIM; k++) for (int i = 0; i < CODES; i++) c[k][i] = 1e9f;
    /* The mean first, then always the block whose weighted error is the largest. */
    double mean[DIM] = { 0 }, w = 0;
    for (int j = 0; j < count; j++) { w += wt[j]; for (int k = 0; k < DIM; k++) mean[k] += wt[j] * pts[j * DIM + k]; }
    for (int k = 0; k < DIM; k++) c[k][0] = (float)(mean[k] / w);
    for (int j = 0; j < count; j++) far[j] = 1e30f;
    for (int i = 1; i < n; i++) {
        int at = 0;
        float most = -1;
        for (int j = 0; j < count; j++) {
            float e = 0;
            for (int k = 0; k < DIM; k++) { float d = pts[j * DIM + k] - c[k][i - 1]; e += d * d; }
            if (e < far[j]) far[j] = e;
            if (far[j] * wt[j] > most) { most = far[j] * wt[j]; at = j; }
        }
        for (int k = 0; k < DIM; k++) c[k][i] = pts[at * DIM + k];
    }
    static double sum[CODES][DIM], ws[CODES], err[CODES];
    static int worst[CODES];
    static float worst_e[CODES];
    for (int r = 0; r <= rounds; r++) {
        memset(sum, 0, sizeof sum); memset(ws, 0, sizeof ws); memset(err, 0, sizeof err);
        for (int i = 0; i < CODES; i++) worst_e[i] = -1;
        total = 0;
        for (int j = 0; j < count; j++) {
            const float *p = &pts[j * DIM];
            float e;
            int i = nearest((const float (*)[CODES])c, n, p, &e);
            idx[j] = (uint8_t)i;
            e *= wt[j];
            total += e; err[i] += e; ws[i] += wt[j];
            if (e > worst_e[i]) { worst_e[i] = e; worst[i] = j; }
            for (int k = 0; k < DIM; k++) sum[i][k] += wt[j] * p[k];
        }
        if (r == rounds) break;
        for (int i = 0; i < n; i++)
            if (ws[i] > 0) for (int k = 0; k < DIM; k++) c[k][i] = (float)(sum[i][k] / ws[i]);
        if (r < rounds - 6)             /* empty entries go to where the error is */
            for (int i = 0; i < n; i++) {
                if (ws[i] > 0) continue;
                int from = 0;
                for (int m = 1; m < n; m++) if (err[m] > err[from]) from = m;
                if (err[from] <= 0) break;
                for (int k = 0; k < DIM; k++) c[k][i] = pts[worst[from] * DIM + k];
                err[from] = 0;
            }
        if (r == rounds - 1)            /* the last assignment sees the rounded colours */
            for (int i = 0; i < n; i++)
                for (int k = 0; k < DIM; k++) if (step[k] > 0) c[k][i] = roundf(c[k][i] / step[k]) * step[k];
    }
    for (int i = 0; i < n; i++) for (int k = 0; k < DIM; k++) book[i * DIM + k] = c[k][i];
    free(far);
    return total;
}
