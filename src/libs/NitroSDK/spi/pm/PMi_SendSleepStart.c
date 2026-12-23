#include <nitro/types.h>

void PMi_SendCommandWords(const u32 *words, s32 n);
BOOL PMi_SetLCDPower(u32 mode, u32 sub, BOOL force, BOOL alt);

#pragma thumb on
s32 PMi_SendSleepStart(u16 a, u16 b) {
    u32 words[2];

    words[0] = 0x03006000;
    PMi_SendCommandWords(words, 1);
    while (PMi_SetLCDPower(0, 2, 0, 1) != 1) {
    }
    words[0] = 0x02006200 | (a & 0xff);
    words[1] = 0x01010000 | (b & 0xffff);
    PMi_SendCommandWords(words, 2);
    return 0;
}
#pragma thumb reset
