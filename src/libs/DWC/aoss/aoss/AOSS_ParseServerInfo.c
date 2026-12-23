// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 type;
    u8 pad1;
    u16 len;
    u16 next;
    u8 data[1];
} UnkStruct_02076ed4_tlv;

typedef struct {
    u8 f0[0x80];
    u8 f80[0x80];
    u8 f100[4];
} UnkStruct_02076ed4;

typedef struct {
    u8 pad0[0x34];
    u32 f34;
    u32 f38;
} UnkStruct_0211dd74;

extern UnkStruct_0211dd74 sAossState;

void AOSS_MemSet(void *dst, s32 v, u32 n);
u32 AOSS_ReadLittleEndian(const u8 *p, s32 n);

s32 AOSS_ParseServerInfo(u8 *src, UnkStruct_02076ed4 *out) {
    UnkStruct_02076ed4_tlv *t;
    s32 n;
    AOSS_MemSet(out, 0, sizeof(*out));
    t = (UnkStruct_02076ed4_tlv *)src;
    for (;;) {
        n = AOSS_NToHs(t->len);
        if (n <= 0) {
            return -1;
        }
        switch (t->type) {
        case 0:
            AOSS_MemCpy(out->f0, t->data, n);
            break;
        case 1:
            AOSS_MemCpy(out->f80, t->data, n);
            break;
        case 2:
            AOSS_MemCpy(out->f100, t->data, n);
            break;
        case 3:
        case 4:
            n = AOSS_NToHs(t->data[0]);
            if (n <= 0) {
                return -2;
            }
            break;
        case 5:
            sAossState.f34 = AOSS_NToHl(AOSS_ReadLittleEndian(t->data, n));
            break;
        case 6:
            sAossState.f38 = AOSS_NToHl(AOSS_ReadLittleEndian(t->data, n));
            break;
        default:
            return -1;
        }
        if (t->next == 0) {
            break;
        }
        t = (UnkStruct_02076ed4_tlv *)(src + AOSS_NToHs(t->next));
    }
    return 0;
}

#pragma thumb reset
