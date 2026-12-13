#include <nitro/types.h>

typedef struct {
    fx32 m[9];
} Mtx33_020cc88c;

void func_020cd9cc(fx32 x);
fx32 func_020cd9a0(void);
void func_020d5158(const void *src, void *dst);

#define RND_020cc88c(v) ((fx32)(((v) + 0x800) >> 12))
#define TRN_020cc88c(v) ((fx32)((v) >> 12))

s32 func_020cc88c(const Mtx33_020cc88c *src, Mtx33_020cc88c *dst)
{
    Mtx33_020cc88c tmp;
    Mtx33_020cc88c *out;
    fx32 c0;
    fx32 c1;
    fx32 c2;
    fx32 det;
    fx32 inv;
    fx32 t1, t2, t4, t5;

    out = (src == dst) ? &tmp : dst;
    c1 = RND_020cc88c((s64)src->m[4] * src->m[8] - (s64)src->m[5] * src->m[7]);
    c0 = RND_020cc88c((s64)src->m[3] * src->m[8] - (s64)src->m[5] * src->m[6]);
    c2 = RND_020cc88c((s64)src->m[3] * src->m[7] - (s64)src->m[4] * src->m[6]);
    det = RND_020cc88c((s64)src->m[0] * c1 - (s64)src->m[1] * c0 + (s64)src->m[2] * c2);
    if (det == 0) {
        return -1;
    }
    func_020cd9cc(det);
    t1 = TRN_020cc88c((s64)src->m[1] * src->m[8] - (s64)src->m[7] * src->m[2]);
    t2 = TRN_020cc88c((s64)src->m[1] * src->m[5] - (s64)src->m[4] * src->m[2]);
    t4 = TRN_020cc88c((s64)src->m[0] * src->m[8] - (s64)src->m[6] * src->m[2]);
    t5 = TRN_020cc88c((s64)src->m[0] * src->m[5] - (s64)src->m[3] * src->m[2]);
    inv = func_020cd9a0();
    out->m[0] = TRN_020cc88c((s64)inv * c1);
    out->m[1] = -TRN_020cc88c((s64)inv * t1);
    out->m[2] = TRN_020cc88c((s64)inv * t2);
    out->m[3] = -TRN_020cc88c((s64)inv * c0);
    out->m[4] = TRN_020cc88c((s64)inv * t4);
    out->m[5] = -TRN_020cc88c((s64)inv * t5);
    out->m[6] = TRN_020cc88c((s64)inv * c2);
    out->m[7] = -TRN_020cc88c((s64)inv * TRN_020cc88c((s64)src->m[0] * src->m[7] - (s64)src->m[6] * src->m[1]));
    out->m[8] = TRN_020cc88c((s64)inv * TRN_020cc88c((s64)src->m[0] * src->m[4] - (s64)src->m[3] * src->m[1]));
    if (out == &tmp) {
        func_020d5158(&tmp, dst);
    }
    return 0;
}
