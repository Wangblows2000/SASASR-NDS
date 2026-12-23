// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u32 f4;
} UnkStruct_02077728;

typedef struct {
    u8 pad0[0x34];
    u32 f34;
} UnkStruct_0211dd74;

typedef struct {
    u8 pad0[0x1c];
    s8 f1c;
} UnkStruct_0211dd94;

extern UnkStruct_0211dd74 sAossState;
extern UnkStruct_0211dd94 data_0211dd94;

void AOSS_MemSet(void *dst, s32 v, u32 n);
u32 AOSS_HToNl(u32 v);
s32 AOSS_SendTo(void *dst, void *buf, u32 len, u32 x, void *hdr, u32 hlen);

s32 AOSS_SendPacket(void *buf, u32 len, s32 flag, void *dst) {
    UnkStruct_02077728 hdr;
    AOSS_MemSet(&hdr, 0, sizeof(hdr));
    hdr.f1 = 2;
    hdr.f2 = AOSS_HToNs(0x5790);
    hdr.f4 = AOSS_HToNl(sAossState.f34);
    if (flag == 0xff || data_0211dd94.f1c == 0) {
        hdr.f4 = -1;
    }
    return AOSS_SendTo(dst, buf, len, 0, &hdr, 8);
}

#pragma thumb reset
