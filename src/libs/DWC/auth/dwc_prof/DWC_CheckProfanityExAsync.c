#include <nitro/types.h>

#pragma thumb on

void DWCi_CheckProfanityAsync(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, char *g);

void DWC_CheckProfanityExAsync(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 mode) {
    char ch;
    if (mode == 0x80) {
        ch = 'A';
    } else {
        ch = *(char *)0x02fffe0f;
    }
    DWCi_CheckProfanityAsync(a, b, c, d, e, f, &ch);
}

#pragma thumb reset
