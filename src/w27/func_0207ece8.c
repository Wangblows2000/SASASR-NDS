#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad[3];
    u8 *obj;
} UnkStruct_02120284;

extern UnkStruct_02120284 data_02120284;
BOOL func_02075b64(void *p);

s32 func_0207ece8(void) {
    u8 st;
    if (!func_02075b64(data_02120284.obj)) {
        data_02120284.f0 = 1;
        return 1;
    }
    st = data_02120284.obj[0x116];
    if (st == 1 || (u8)(st + 253) <= 2) {
        return 0;
    }
    return 2;
}

#pragma thumb reset
