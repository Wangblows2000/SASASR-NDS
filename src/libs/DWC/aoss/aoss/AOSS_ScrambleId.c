// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/rc4.h>

#pragma thumb on

void AOSS_MakeScrambleMask(s32 round, char *out, s32 len, const char *key, s32 keylen);
void AOSS_XorSecondHalf(char *tmp, u8 *buf, s32 len);
void AOSS_SwapHalves(u8 *buf, s32 len, void *tmp2);

s32 AOSS_ScrambleId(u8 *buf, s32 len, const char *key, s32 keylen) {
    char *tmp;
    void *tmp2;
    s32 i;
    tmp = AOSS_Alloc(len / 2);
    if (tmp == NULL) {
        return -1;
    }
    tmp2 = AOSS_Alloc(len);
    if (tmp2 == NULL) {
        AOSS_Free(tmp);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        AOSS_MakeScrambleMask(i, tmp, len, key, keylen);
        AOSS_XorSecondHalf(tmp, buf, len);
        AOSS_SwapHalves(buf, len, tmp2);
    }
    AOSS_Free(tmp);
    AOSS_Free(tmp2);
    return 0;
}

#pragma thumb reset
