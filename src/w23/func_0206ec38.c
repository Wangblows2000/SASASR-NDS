#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 2;
    u8 hi : 6;
} UnkBits_0206ec38;

void func_020d5208(const void *src, void *dst, u32 n);
void func_02070a40(void *a, void *b);
void func_020709d8(void *a, void *b);

BOOL func_0206ec38(u8 *o, s32 kind, u8 *out) {
    switch (kind) {
    case 2:
        o += 0x100;
    case 1:
        o += 0x100;
    case 0:
        out[0] = ((UnkBits_0206ec38 *)(o + 0xe6))->lo;
        func_020d5208(o + 0x80, out + 2, 0x10);
        break;
    case 5:
        o += 0x100;
    case 4:
        o += 0x100;
    case 3:
        out[0] = 1;
        func_020d5208(o + 0xd1, out + 2, 5);
        break;
    case 6:
        out[0] = 2;
        func_02070a40(o + 0x47c + o[0xd13] * 0xc0, out + 2);
        break;
    case 7:
        out[0] = 2;
        func_020709d8(o + 0x47c + o[0xd13] * 0xc0, out + 2);
        break;
    case 8:
    case 9:
        break;
    }
    if (out[0] != 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
