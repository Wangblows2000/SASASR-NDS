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

extern UnkWork_020889d4 *sWork_util_config;

void MI_CpuFill8(void *dst, s32 v, u32 n);
s32 DWCUtilString_GetLength(const u8 *s, s32 max);
s32 DWCUtilConfig_HexCharToValue(s32 c);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

void DWCUtilConfig_SetWepKey(const u8 *key) {
    s32 i;
    s32 len;
    u8 *dst;
    s32 hi;

    MI_CpuFill8(sWork_util_config->key, 0, 0x10);
    len = DWCUtilString_GetLength(key, 0x20);
    switch (len) {
    case 0:
    case 10:
    case 0x1a:
    case 0x20:
        sWork_util_config->type = 0;
        dst = sWork_util_config->key;
        for (i = 0; i < len; i += 2) {
            hi = DWCUtilConfig_HexCharToValue(key[i]);
            *dst++ = (hi << 4) + DWCUtilConfig_HexCharToValue(key[i + 1]);
        }
        break;
    default:
        sWork_util_config->type = 1;
        MI_CpuCopy8(key, sWork_util_config->key, 0x10);
        break;
    }
    switch (len) {
    case 0:
        sWork_util_config->mode = 0;
        break;
    case 5:
    case 10:
        sWork_util_config->mode = 1;
        break;
    case 13:
    case 0x1a:
        sWork_util_config->mode = 2;
        break;
    default:
        sWork_util_config->mode = 3;
        break;
    }
}

#pragma thumb reset
