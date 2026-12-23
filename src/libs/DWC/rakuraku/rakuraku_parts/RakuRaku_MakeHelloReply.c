// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct Info Info;
typedef struct UnkStruct_0211ecf0_RakuRaku_MakeHelloReply UnkStruct_0211ecf0_RakuRaku_MakeHelloReply;

struct Info { u16 v; Bytes7 s; };

struct UnkStruct_0211ecf0_RakuRaku_MakeHelloReply { u8 pad0[0x50]; s32 x50; };

#pragma thumb on

void RakuRaku_MakeHelloReply(void *arg) {
    Info info;
    u8 *p;
    info.v = 0x100;
    info.s = kRakuRakuSecurityTypes;
    p = RakuRaku_WriteRecord((*(u8 * *)&sRakuRakuConfig), 1, &info, 2);
    p = RakuRaku_WriteRecord(p, 2, &info, 2);
    if ((*(UnkStruct_0211ecf0_RakuRaku_MakeHelloReply *)&sRakuRaku).x50 != 0) {
        p = RakuRaku_WriteRecord(p, 5, &info, 2);
    }
    p = RakuRaku_WriteRecord(p, 3, &info.s, 7);
    if ((*(UnkStruct_0211ecf0_RakuRaku_MakeHelloReply *)&sRakuRaku).x50 != 0) {
        p = RakuRaku_WriteRecord(p, 4, sRakuRakuOwnMac, 6);
    }
    RakuRaku_MakePacket(arg, 2, sRakuRakuMessage, p - (*(u8 * *)&sRakuRakuConfig) + 8, 0);
}

#pragma thumb reset
