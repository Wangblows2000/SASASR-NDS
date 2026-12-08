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
} UnkStruct_020771c0_tlv;

s32 func_020771c0(u8 *src, void *dst) {
    UnkStruct_020771c0_tlv *t = (UnkStruct_020771c0_tlv *)(src + 6);
    s32 n = func_02077ce0(t->len);
    if (n <= 0) {
        return -1;
    }
    if (t->type != 0x70) {
        return -1;
    }
    func_02077bc4(dst, t->data, n);
    return 0;
}

#pragma thumb reset
