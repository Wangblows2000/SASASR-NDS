#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u8 timer[4];    /* 0x04 */
} UnkTimers_02085428;

typedef struct {
    u8 v[4];
} UnkKeys_020fdb30;

extern UnkKeys_020fdb30 data_020fdb30;

void func_02085428(void) {
    UnkKeys_020fdb30 keys = data_020fdb30;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (data_0212030c.f0 == keys.v[i]) {
            ((UnkTimers_02085428 *)data_0212030c.f8)->timer[(u32)i] = 0x14;
            if (i & 1) {
                ((UnkTimers_02085428 *)data_0212030c.f8)->timer[(u32)(i - 1)] = 0;
                return;
            }
            ((UnkTimers_02085428 *)data_0212030c.f8)->timer[(u32)(i + 1)] = 0;
            return;
        }
    }
}

#pragma thumb reset
