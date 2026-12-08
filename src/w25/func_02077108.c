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
} UnkStruct_02077108_tlv;

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8[0x28];
    u8 f30[0x40];
} UnkStruct_02077108;

s32 func_02077108(u8 *src, UnkStruct_02077108 *out) {
    UnkStruct_02077108_tlv *t = (UnkStruct_02077108_tlv *)(src + 6);
    u32 n;
    for (;;) {
        n = func_02077ce0(t->len);
        switch (t->type) {
        case 0x30:
        case 0x40:
            if (n > 0x40) {
                return -1;
            }
            break;
        case 0x35:
        case 0x45:
            if (n > 0x21) {
                return -1;
            }
            break;
        }
        switch (t->type) {
        case 0x30:
        case 0x40:
            func_02077bc4(out->f30, t->data, n);
            out->f4 = n;
            break;
        case 0x35:
        case 0x45:
            if (n != 0 && t->data[n - 1] != 0) {
                return -1;
            }
            func_02077bc4(out->f8, t->data, n);
            break;
        default:
            return -1;
        }
        if (t->next == 0) {
            break;
        }
        t = (UnkStruct_02077108_tlv *)(src + 6 + func_02077ce0(t->next));
    }
    return 0;
}

#pragma thumb reset
