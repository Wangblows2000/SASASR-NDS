#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u8 timer[4];    /* 0x04 */
} UnkTimers_020853f8;

void func_020848a0(void);

void func_020853f8(void) {
    s32 i;
    u8 *t;
    for (i = 0; i < 4; i++) {
        t = (u8 *)data_0212030c.f8 + i;
        if (t[4] != 0) {
            t[4]--;
            t = (u8 *)data_0212030c.f8 + i;
            if (t[4] == 0) {
                func_020848a0();
            }
        }
    }
}

#pragma thumb reset
