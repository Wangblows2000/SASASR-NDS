#include <nitro/types.h>

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} UnkLcg_020be2cc;

extern u8 pool_initialized;
extern u8 pool[0x14];
extern UnkLcg_020be2cc CPSiRand32ctx;

void CPSi_sha1_init(void *h);
void CPSi_sha1_calc(void *h, const void *data, u32 n);
void CPSi_sha1_result_prng(void *h, void *out);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 en);
void CPS_SslAddRandomSeed(const void *data, u32 n);

#pragma thumb on
void set_random(u8 *out, s32 len) {
    u8 sha[0x5c];
    u8 digest[0x14];
    u32 v;
    s32 i;
    s32 j;
    s32 k;
    s32 en;
    u32 c;
    if (!pool_initialized) {
        CPSiRand32ctx.x = CPSiRand32ctx.mul * CPSiRand32ctx.x + CPSiRand32ctx.add;
        v = (u32)(CPSiRand32ctx.x >> 32);
        CPS_SslAddRandomSeed(&v, 4);
    }
    i = 0x14;
    for (j = 0; j < len; i++) {
        if (i == 0x14) {
            CPSi_sha1_init(sha);
            en = OS_DisableInterrupts();
            CPSi_sha1_calc(sha, pool, 0x14);
            CPSi_sha1_result_prng(sha, digest);
            c = 1;
            for (k = 0x13; k >= 0; k--) {
                v = pool[k] + digest[k] + c;
                pool[k] = v;
                c = v >> 8;
            }
            OS_RestoreInterrupts(en);
            i = 0;
        }
        if (digest[i] != 0)
            out[j++] = digest[i];
    }
}
#pragma thumb reset
