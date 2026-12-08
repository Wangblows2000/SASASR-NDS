// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 addr[6];
    u16 f6;
} UnkStruct_02076e88;

extern char data_0210d4dc[];

s32 func_02077ba4(const void *a, const void *b, u32 n);
void func_020779fc(void *p, u32 n, const char *key, u32 keylen);

s32 func_02076e88(UnkStruct_02076e88 *a, UnkStruct_02076e88 *b) {
    s32 ret = 0;
    func_020779fc(b, 8, data_0210d4dc, func_02077cf8(data_0210d4dc));
    if (func_02077ba4(a, b, 6) != 0) {
        ret -= 1;
    } else if (func_02077ce0(a->f6) + 1 != func_02077ce0(b->f6)) {
        ret -= 2;
    }
    return ret;
}

#pragma thumb reset
