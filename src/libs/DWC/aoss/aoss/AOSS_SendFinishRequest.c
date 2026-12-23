// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u8 *f14;
} UnkStruct_0211dd74;

typedef struct {
    u8 pad0[0x10];
    u8 f10[8];
} UnkStruct_02077584;

extern UnkStruct_0211dd74 sAossState;
extern char data_0210d4dc[];

void AOSS_MemSet(void *dst, s32 v, u32 n);
void AOSS_ScrambleId(void *p, u32 n, const char *key, u32 keylen);
void AOSS_WriteHeader(u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e, void *key);
void AOSS_SendPacket(u8 *buf, u32 a, u32 b, void *c);

s32 AOSS_SendFinishRequest(void *a, UnkStruct_02077584 *b, void *c) {
    u8 *buf = sAossState.f14;
    u8 key[8];
    AOSS_MemSet(buf, 0, 0x5dc);
    AOSS_MemCpy(key, b->f10, 8);
    AOSS_ScrambleId(key, 8, data_0210d4dc, AOSS_StrLen(data_0210d4dc));
    AOSS_WriteHeader(buf, 0x3000, 0, 0, 0, 0x11, key);
    AOSS_SendPacket(buf, 0x18, 0, c);
    return 0;
}

#pragma thumb reset
