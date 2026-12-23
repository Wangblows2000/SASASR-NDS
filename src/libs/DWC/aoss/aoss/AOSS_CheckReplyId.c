// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 addr[6];
    u16 f6;
} UnkStruct_02076e88;

extern char data_0210d4dc[];

s32 AOSS_MemCmp(const void *a, const void *b, u32 n);
void AOSS_ScrambleId(void *p, u32 n, const char *key, u32 keylen);

s32 AOSS_CheckReplyId(UnkStruct_02076e88 *a, UnkStruct_02076e88 *b) {
    s32 ret = 0;
    AOSS_ScrambleId(b, 8, data_0210d4dc, AOSS_StrLen(data_0210d4dc));
    if (AOSS_MemCmp(a, b, 6) != 0) {
        ret -= 1;
    } else if (AOSS_NToHs(a->f6) + 1 != AOSS_NToHs(b->f6)) {
        ret -= 2;
    }
    return ret;
}

#pragma thumb reset
