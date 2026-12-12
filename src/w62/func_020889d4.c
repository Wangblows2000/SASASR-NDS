#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x480];
    u8 key[0x10];
    u8 pad490[0x4e6 - 0x490];
    u8 mode : 2;
    u8 type : 6;
} UnkWork_020889d4;

extern UnkWork_020889d4 *data_02120364;

void func_020d5174(void *dst, s32 v, u32 n);
s32 func_0208e058(const u8 *s, s32 max);
s32 func_0208919c(s32 c);
void func_020d5208(const void *src, void *dst, u32 n);

void func_020889d4(const u8 *key) {
    s32 i;
    s32 len;
    u8 *dst;
    s32 hi;

    func_020d5174(data_02120364->key, 0, 0x10);
    len = func_0208e058(key, 0x20);
    switch (len) {
    case 0:
    case 10:
    case 0x1a:
    case 0x20:
        data_02120364->type = 0;
        dst = data_02120364->key;
        for (i = 0; i < len; i += 2) {
            hi = func_0208919c(key[i]);
            *dst++ = (hi << 4) + func_0208919c(key[i + 1]);
        }
        break;
    default:
        data_02120364->type = 1;
        func_020d5208(key, data_02120364->key, 0x10);
        break;
    }
    switch (len) {
    case 0:
        data_02120364->mode = 0;
        break;
    case 5:
    case 10:
        data_02120364->mode = 1;
        break;
    case 13:
    case 0x1a:
        data_02120364->mode = 2;
        break;
    default:
        data_02120364->mode = 3;
        break;
    }
}

#pragma thumb reset
