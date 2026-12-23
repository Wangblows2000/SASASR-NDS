#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u8 padc[0x104]; } UnkOpts_0204e62c;
typedef struct { u8 pad[0x1324]; u8 f1324; u8 pad1325[0xb]; s32 f1330; } UnkStruct_0204e62c;
s32 DWC_RnkGetScoreAsync(void *, u32, u32, UnkOpts_0204e62c *);
void Leaderboards_RequestOrder(UnkStruct_0204e62c *o, u32 a, u32 b) {
    UnkOpts_0204e62c opts;
    s32 r;
    if (o->f1324 == 0) {
        opts.f0 = 8;
        opts.f8 = 0;
        opts.f4 = 0;
        r = DWC_RnkGetScoreAsync(NULL, a, b, &opts);
        o->f1330 = 4;
        switch (r) {
        case 0:
            o->f1324 = 1;
            break;
        case 1:
            break;
        case 2:
            break;
        case 10:
            break;
        case 11:
            break;
        case 12:
            break;
        }
    }
}
#pragma thumb reset
