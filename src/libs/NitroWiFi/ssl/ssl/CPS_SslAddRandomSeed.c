#include <nitro/types.h>

extern u8 pool_initialized;
extern u8 pool[0x14];

void CPSi_sha1_init(void *h);
void CPSi_sha1_calc(void *h, const void *data, u32 n);
void CPSi_sha1_result(void *h, void *out);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 en);

#pragma thumb on
void CPS_SslAddRandomSeed(const void *data, u32 n) {
    u8 sha[0x5c];
    s32 en;
    CPSi_sha1_init(sha);
    en = OS_DisableInterrupts();
    CPSi_sha1_calc(sha, pool, 0x14);
    CPSi_sha1_calc(sha, data, n);
    CPSi_sha1_result(sha, pool);
    OS_RestoreInterrupts(en);
    pool_initialized = 1;
}
#pragma thumb reset
