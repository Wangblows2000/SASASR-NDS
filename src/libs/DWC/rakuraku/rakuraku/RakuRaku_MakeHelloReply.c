// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[7]; } Bytes7;
typedef struct { u16 v; Bytes7 s; } Info;
typedef struct { u8 pad0[0x50]; s32 x50; } UnkStruct_0211ecf0;

extern Bytes7 kRakuRakuSecurityTypes;
extern u8 *sRakuRakuConfig;
extern UnkStruct_0211ecf0 sRakuRaku;
extern u8 sRakuRakuOwnMac[];
extern u8 sRakuRakuMessage[];

u8 *RakuRaku_WriteRecord(u8 *p, int tag, const void *src, u32 n);
void RakuRaku_MakePacket(void *a, int b, void *c, s32 d, int e);

void RakuRaku_MakeHelloReply(void *arg) {
    Info info;
    u8 *p;
    info.v = 0x100;
    info.s = kRakuRakuSecurityTypes;
    p = RakuRaku_WriteRecord(sRakuRakuConfig, 1, &info, 2);
    p = RakuRaku_WriteRecord(p, 2, &info, 2);
    if (sRakuRaku.x50 != 0) {
        p = RakuRaku_WriteRecord(p, 5, &info, 2);
    }
    p = RakuRaku_WriteRecord(p, 3, &info.s, 7);
    if (sRakuRaku.x50 != 0) {
        p = RakuRaku_WriteRecord(p, 4, sRakuRakuOwnMac, 6);
    }
    RakuRaku_MakePacket(arg, 2, sRakuRakuMessage, p - sRakuRakuConfig + 8, 0);
}

#pragma thumb reset
