#include <nitro/types.h>

#pragma thumb on

void OS_Terminate(void);

void MIi_CheckAnotherAutoDMA(u32 ch, u32 mode) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u32 cnt;
        u32 m;
        if (i == ch) {
            continue;
        }
        cnt = *(vu32 *)(0x040000b8 + i * 12);
        if (!(cnt & 0x80000000)) {
            continue;
        }
        m = cnt & 0x38000000;
        if (m == mode) {
            continue;
        }
        if (m == 0x08000000 && mode == 0x10000000) {
            continue;
        }
        if (m == 0x10000000 && mode == 0x08000000) {
            continue;
        }
        if (m == 0x18000000 || m == 0x20000000 || m == 0x28000000 || m == 0x30000000 ||
            m == 0x38000000 || m == 0x08000000 || m == 0x10000000) {
            OS_Terminate();
        }
    }
}

#pragma thumb reset
