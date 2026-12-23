#include <nitro/types.h>

s32 PMi_SendCommandWordsAsync(const u32 *words, s32 n, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg);

#pragma thumb on
s32 PM_SendUtilityCommandAsync(u32 reg, u32 val, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg) {
    u32 words[2];

    words[0] = 0x02006100 | (u8)reg;
    words[1] = 0x01010000 | (u16)val;
    return PMi_SendCommandWordsAsync(words, 2, data, cb, arg);
}
#pragma thumb reset
