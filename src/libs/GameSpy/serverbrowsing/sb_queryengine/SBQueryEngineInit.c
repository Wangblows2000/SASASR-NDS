#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8[0xc];
    u8 f14[0xc];
    s32 f20;
    u32 pad24;
    u32 f28;
    u8 pad2c[0x14];
    u32 f40;
    u32 f44;
    u32 f48;
} UnkStruct_020b2360;

extern s32 __GSIACResult;
void SocketStartUp(void);
s32 socket(s32 domain, s32 type, s32 proto);
void FIFOClear(void *list);

void SBQueryEngineInit(UnkStruct_020b2360 *c, u32 a, u32 b, s32 flag, u32 e, u32 f) {
    if (flag == 0 && __GSIACResult != 1) {
        return;
    }
    SocketStartUp();
    c->f44 = e;
    c->f0 = b;
    c->f48 = f;
    c->f4 = a;
    c->f40 = 0;
    c->f28 = 0;
    c->f20 = socket(2, 2, 0);
    FIFOClear(c->f14);
    FIFOClear(c->f8);
}

#pragma thumb reset
