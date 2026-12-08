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

extern UnkStruct_0211dd74 data_0211dd74;

void func_02077bd4(void *dst, s32 v, u32 n);
u32 func_02076f90(const u8 *p, s32 n);

s32 func_02076ed4(u8 *src, UnkStruct_02076ed4 *out) {
    UnkStruct_02076ed4_tlv *t;
    s32 n;
    func_02077bd4(out, 0, sizeof(*out));
    t = (UnkStruct_02076ed4_tlv *)src;
    for (;;) {
        n = func_02077ce0(t->len);
        if (n <= 0) {
            return -1;
        }
        switch (t->type) {
        case 0:
            func_02077bc4(out->f0, t->data, n);
            break;
        case 1:
            func_02077bc4(out->f80, t->data, n);
            break;
        case 2:
            func_02077bc4(out->f100, t->data, n);
            break;
        case 3:
        case 4:
            n = func_02077ce0(t->data[0]);
            if (n <= 0) {
                return -2;
            }
            break;
        case 5:
            data_0211dd74.f34 = func_02077cb8(func_02076f90(t->data, n));
            break;
        case 6:
            data_0211dd74.f38 = func_02077cb8(func_02076f90(t->data, n));
            break;
        default:
            return -1;
        }
        if (t->next == 0) {
            break;
        }
        t = (UnkStruct_02076ed4_tlv *)(src + func_02077ce0(t->next));
    }
    return 0;
}

#pragma thumb reset
