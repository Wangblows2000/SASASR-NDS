#ifndef W29_SLOT364_H
#define W29_SLOT364_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 f0[0xc0];
    u8 fc0[4];
    u8 fc4[4];
    u8 fc8[4];
    u8 fcc[4];
    u8 fd0;
    u8 fd1[0x16];
    u8 fe7;
    u8 fe8[8];
} UnkBody_w29_f0;

typedef struct {
    UnkBody_w29_f0 b;
    union {
        u8 ff0[0x10];
        struct {
            u8 f4f0[4];
            u8 idx;
            u8 f4f5;
            u8 f4f6;
        } c;
    } u;
} UnkSlot_w29_100;

typedef struct {
    UnkSlot_w29_100 s[5];
} UnkStruct_02120364;

extern UnkStruct_02120364 *sWork_util_config;

#ifdef __cplusplus
}
#endif
#endif
