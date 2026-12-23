#include <nitro/types.h>
#include <w29/slot364.h>

#pragma thumb on

extern u8 kZeroIpAddr_util_config[];
s32 memcmp(const void *a, const void *b, u32 n);
void DWCi_BACKUPlConvMaskAddr(u8 v, void *p);

void DWCUtilConfig_BeginEdit(s32 i) {
    UnkStruct_02120364 *w = sWork_util_config;

    w->s[4].b = w->s[i].b;
    w->s[4].u.c.idx = i;
    if (memcmp(w->s[i].b.fc0, kZeroIpAddr_util_config, 4) != 0) {
        sWork_util_config->s[4].u.c.f4f5 = FALSE;
    } else {
        sWork_util_config->s[4].u.c.f4f5 = TRUE;
    }
    if (memcmp(w->s[i].b.fc8, kZeroIpAddr_util_config, 4) != 0 ||
        memcmp(w->s[i].b.fcc, kZeroIpAddr_util_config, 4) != 0) {
        sWork_util_config->s[4].u.c.f4f6 = FALSE;
    } else {
        sWork_util_config->s[4].u.c.f4f6 = TRUE;
    }
    DWCi_BACKUPlConvMaskAddr(w->s[i].b.fd0, sWork_util_config->s[4].u.c.f4f0);
}

#pragma thumb reset
