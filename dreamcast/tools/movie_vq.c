/* VQ encoder for movie pictures, compiled and used by convert_movie.py.
 *
 * A picture is cut into tiles. Every 2x2 block of a tile becomes one of 256 entries of the code book
 * of the tile. An entry is one block: four luma values and one U V pair, which is all the original
 * codec stores for a block, so the choice of the entry is the only loss. The code books start from
 * those of the previous picture; that is quick and keeps still parts of the picture still. */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
typedef uint8_t u8;
#define CODES 256
#define DIM 6                       /* Y at (0,0) (0,1) (1,0) (1,1), U, V */

typedef struct { float c[DIM][CODES]; } Book;

static int nearest(const Book *b, const float *p, float *dist) {
    float d[CODES] __attribute__((aligned(64)));
    memset(d, 0, sizeof d);
    for (int k = 0; k < DIM; k++) {
        float v = p[k];
        const float *c = b->c[k];
        for (int i = 0; i < CODES; i++) d[i] += (c[i] - v) * (c[i] - v);
    }
    float m = d[0];
    for (int i = 1; i < CODES; i++) m = d[i] < m ? d[i] : m;
    int i = 0;
    while (i < CODES - 1 && d[i] != m) i++;
    *dist = m;
    return i;
}

/* Lloyd iterations. Entries that save little error move to the cells with the largest error. */
static void refine(Book *b, const float *pts, const float *wt, int n, u8 *idx, int rounds) {
    for (int r = 0; r <= rounds; r++) {
        double sum[CODES][DIM], w[CODES], e[CODES];
        int far[CODES];
        float fard[CODES];
        memset(sum, 0, sizeof sum);
        memset(w, 0, sizeof w);
        memset(e, 0, sizeof e);
        for (int i = 0; i < CODES; i++) far[i] = -1, fard[i] = -1;
        for (int i = 0; i < n; i++) {
            float d;
            int c = nearest(b, pts + i * DIM, &d);
            idx[i] = c;
            d *= wt[i];
            e[c] += d;
            w[c] += wt[i];
            if (d > fard[c]) fard[c] = d, far[c] = i;
            for (int k = 0; k < DIM; k++) sum[c][k] += wt[i] * pts[i * DIM + k];
        }
        if (r == rounds) break;
        for (int c = 0; c < CODES; c++)
            if (w[c] > 0) for (int k = 0; k < DIM; k++) b->c[k][c] = sum[c][k] / w[c];
        if (r > rounds - 3) continue;
        /* give unused entries, and a few cheap ones, to the farthest points of expensive cells */
        int budget = 24;
        for (int c = 0; c < CODES; c++) {
            int worst = 0;
            for (int j = 1; j < CODES; j++) if (e[j] > e[worst]) worst = j;
            if (far[worst] < 0 || e[worst] < 1e-3) break;
            if (w[c] > 0) {
                if (budget <= 0) continue;
                /* cost of removing c: its points go to the nearest other entry */
                float best = 1e30f;
                for (int j = 0; j < CODES; j++) {
                    float d = 0;
                    if (j == c || w[j] <= 0) continue;
                    for (int k = 0; k < DIM; k++) d += (b->c[k][j] - b->c[k][c]) * (b->c[k][j] - b->c[k][c]);
                    if (d < best) best = d;
                }
                if (w[c] * best > 0.35 * e[worst] || c == worst) continue;
                budget--;
            }
            for (int k = 0; k < DIM; k++) b->c[k][c] = pts[far[worst] * DIM + k];
            w[c] = 1e-9;
            e[c] = 0;
            e[worst] *= 0.125;
            far[worst] = -1;
        }
    }
}

/* Bits of v at the even positions: the PVR stores index bytes in Morton order. */
static uint32_t spread(uint32_t v) {
    uint32_t r = 0;
    for (int b = 0; b < 8; b++) r |= (v >> b & 1) << (b * 2);
    return r;
}

/* y: frames x h x w; uv: frames x h/2 x w/2 x 2. One tile (tx, ty, tw, th) of every frame.
 * out: frames x stride, the tile's data at offset: 2 KB code book, then the index bytes.
 * dec: decoded tile written back in the layout of y and uv. */
void encode_tile(const float *y, const float *uv, int frames, int w, int h, int tx, int ty, int tw, int th,
                 float wu, float wv, float flat, int rounds, u8 *out, long stride, long offset, u8 *ydec, u8 *uvdec) {
    int bw = tw / 2, bh = th / 2, n = bw * bh;
    float *pts = malloc(sizeof(float) * n * DIM), *wt = malloc(sizeof(float) * n);
    float *prev = calloc(n * DIM, sizeof(float));
    u8 *idx = malloc(n);
    Book *book = aligned_alloc(64, sizeof(Book)), *alt = aligned_alloc(64, sizeof(Book));
    for (int f = 0; f < frames; f++) {
        const float *fy = y + (long)f * w * h, *fu = uv + (long)f * (w / 2) * (h / 2) * 2;
        double change = 0;
        for (int j = 0; j < bh; j++)
            for (int i = 0; i < bw; i++) {
                float *p = pts + (j * bw + i) * DIM;
                const float *s = fy + (ty + j * 2) * w + tx + i * 2;
                const float *c = fu + ((ty / 2 + j) * (w / 2) + tx / 2 + i) * 2;
                p[0] = s[0]; p[1] = s[w]; p[2] = s[1]; p[3] = s[w + 1];
                p[4] = c[0] * wu; p[5] = c[1] * wv;
                float m = (p[0] + p[1] + p[2] + p[3]) / 4, v = 0;
                for (int k = 0; k < 4; k++) v += (p[k] - m) * (p[k] - m);
                wt[j * bw + i] = 1.0f / (1.0f + flat * sqrtf(v));   /* errors show most where the picture is smooth */
                for (int k = 0; k < DIM; k++) {
                    float d = p[k] - prev[(j * bw + i) * DIM + k];
                    change += d * d;
                }
            }
        if (f == 0 || change > 0) {
            int cut = f == 0 || change / n > 1500;
            if (cut) {
                for (int c = 0; c < CODES; c++)
                    for (int k = 0; k < DIM; k++) book->c[k][c] = pts[((long)c * 2654435761u % n) * DIM + k];
            }
            refine(book, pts, wt, n, idx, cut ? rounds * 2 : rounds);
            memcpy(prev, pts, sizeof(float) * n * DIM);
            /* round to the texture's 8 bits and choose again */
            u8 q[CODES][DIM];
            for (int c = 0; c < CODES; c++)
                for (int k = 0; k < DIM; k++) {
                    float s = k < 4 ? 1 : k == 4 ? wu : wv, v = roundf(book->c[k][c] / s);
                    q[c][k] = v < 0 ? 0 : v > 255 ? 255 : v;
                    alt->c[k][c] = q[c][k] * s;
                }
            float d;
            for (int i = 0; i < n; i++) idx[i] = nearest(alt, pts + i * DIM, &d);
            u8 *o = out + f * stride + offset;
            for (int c = 0; c < CODES; c++) {       /* four 16-bit texels: chroma low, luma high */
                u8 t[8] = { q[c][4], q[c][0], q[c][4], q[c][1], q[c][5], q[c][2], q[c][5], q[c][3] };
                memcpy(o + c * 8, t, 8);
            }
            int side = bw < bh ? bw : bh;
            for (int j = 0; j < bh; j++)
                for (int i = 0; i < bw; i++)
                    o[2048 + (spread(i % side) << 1 | spread(j % side)) + (i / side + j / side) * side * side] = idx[j * bw + i];
            for (int j = 0; j < bh; j++)
                for (int i = 0; i < bw; i++) {
                    const u8 *e = q[idx[j * bw + i]];
                    u8 *s = ydec + (long)f * w * h + (ty + j * 2) * w + tx + i * 2;
                    u8 *c = uvdec + ((long)f * (h / 2) * (w / 2) + (ty / 2 + j) * (w / 2) + tx / 2 + i) * 2;
                    s[0] = e[0]; s[w] = e[1]; s[1] = e[2]; s[w + 1] = e[3]; c[0] = e[4]; c[1] = e[5];
                }
        } else {
            memcpy(out + f * stride + offset, out + (f - 1) * stride + offset, 2048 + n);
            u8 *s = ydec + ((long)f * h + ty) * w + tx, *c = uvdec + (((long)f * h + ty) / 2 * (w / 2) + tx / 2) * 2;
            for (int j = 0; j < th; j++) memcpy(s + j * w, s + j * w - w * h, tw);
            for (int j = 0; j < bh; j++) memcpy(c + j * w, c + j * w - w * h / 2, tw);
        }
    }
    free(pts);
    free(wt);
    free(prev);
    free(idx);
    free(book);
    free(alt);
}
