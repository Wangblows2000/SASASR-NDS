#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 pad8[3];
    u32 f14;
    u32 f18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} UnkStruct_0212170c;

extern UnkStruct_0212170c data_0212170c;
extern u8 data_0211193c[];
extern u8 data_02111958[];
extern u8 data_02111974[];
u32 func_020affbc(u32 a, void *b);

BOOL func_020affe8(void) {
    if (data_0212170c.f28 == 0) {
        data_0212170c.f28 = func_020affbc(data_0212170c.f4, data_0211193c);
    }
    if (data_0212170c.f24 == 0) {
        data_0212170c.f24 = func_020affbc(data_0212170c.f18, data_02111958);
    }
    if (data_0212170c.f20 == 0) {
        data_0212170c.f20 = func_020affbc(data_0212170c.f14, data_02111974);
    }
    if (data_0212170c.f28 == 0 || data_0212170c.f24 == 0 || data_0212170c.f20 == 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
