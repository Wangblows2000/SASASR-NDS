#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} UnkRect_02084e40;

typedef struct {
    u16 hdr;
    UnkRect_02084e40 r[4];
} UnkTab_020fda88;

typedef struct {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    u16 x4;
} UnkObj_0212030c;

extern UnkObj_0212030c data_0212030c;
extern u8 data_020fdee8[];
extern UnkTab_020fda88 data_020fda88;
extern u8 data_020fdaaa[];
extern u8 data_020fdae8[][8];

BOOL func_0208d9e8(void *rect);
BOOL func_0208db08(UnkRect_02084e40 *rect);
s32 func_020cda5c(s32 a, s32 b);

s32 func_02084e40(void) {
    UnkRect_02084e40 r;
    s32 idx;
    s32 i;
    s32 off;

    if (!func_0208d9e8(data_020fdee8)) {
        return 0xe;
    }
    idx = func_020cda5c(data_0212030c.x4, 0x1d);
    r = data_020fda88.r[1];
    for (i = 0; i < 4; i++, idx++) {
        if (idx != 2 && idx != 6 && func_0208db08(&r)) {
            return data_020fdaaa[idx];
        }
        r.y += 0x1d;
    }
    idx = func_020cda5c(data_0212030c.x4, 0x1d);
    for (i = 0; i < 4; i++, idx++) {
        if (idx == 2) {
            r = data_020fda88.r[3];
            off = i * 0x1d;
            r.y += (u16)off;
            if (func_0208db08(&r)) {
                return 2;
            }
            r = data_020fda88.r[2];
            r.y += (u16)off;
            if (func_0208db08(&r)) {
                return 3;
            }
            break;
        }
    }
    idx = func_020cda5c(data_0212030c.x4, 0x1d);
    for (i = 0; i < 4; i++, idx++) {
        if (idx == 6) {
            r = data_020fda88.r[3];
            off = i * 0x1d;
            r.y += (u16)off;
            if (func_0208db08(&r)) {
                return 7;
            }
            r = data_020fda88.r[2];
            r.y += (u16)off;
            if (func_0208db08(&r)) {
                return 8;
            }
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_0208d9e8(data_020fdae8[i])) {
            return i + 0xb;
        }
    }
    return 0xe;
}

#pragma thumb reset
