// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x38]; s32 x38; u8 pad1[0x78 - 0x3c]; s32 x78; } UnkStruct_0211ecf0;
typedef struct { u8 pad0[0xc]; s32 xc; } UnkStruct_0210d514;
extern UnkStruct_0211ecf0 sRakuRaku;
extern UnkStruct_0210d514 sRakuRakuConfig;
u32 RakuRaku_GetTimeMs(void);

BOOL RakuRaku_GetStatus(s32 *out) {
    out[0] = sRakuRaku.x38;
    if (sRakuRakuConfig.xc == -1) {
        out[1] = -1;
    } else {
        out[1] = sRakuRakuConfig.xc - RakuRaku_GetTimeMs();
    }
    out[2] = sRakuRaku.x78;
    return TRUE;
}

#pragma thumb reset
