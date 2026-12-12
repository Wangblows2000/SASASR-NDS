#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 x0;
    u32 *x4;
    u8 x8[0x21];
    u8 x29;
    u8 x2a;
} UnkStruct_02120300;

extern UnkStruct_02120300 *data_02120300;

void func_0207f15c(s32 *a, s32 *b);
void func_0207c708(s32 a, s32 b, s32 c);
s32 func_0208e058(const u8 *s, s32 max);

BOOL func_02083158(void) {
    s32 a;
    s32 b;
    s32 len;
    s32 i;
    u8 c;

    func_0207f15c(&a, &b);
    if (b == 1) {
        func_0207c708(0x35, -1, 0);
    }
    func_0207f15c(&a, &b);
    if (a == 0) {
        if (data_02120300->x8[0] != 0) {
            return TRUE;
        }
        return FALSE;
    }
    if (b == 1 && data_02120300->x8[0] == 0) {
        return FALSE;
    }
    len = func_0208e058(data_02120300->x8, 0x20);
    switch (len) {
    case 0:
    case 5:
    case 13:
    case 16:
        return TRUE;
    case 10:
    case 26:
    case 32:
        for (i = 0; i < len; i++) {
            c = data_02120300->x8[i];
            if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
                continue;
            }
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
