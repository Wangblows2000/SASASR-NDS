#ifndef W29_WM360_H
#define W29_WM360_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 f0[0x20];
    u8 f20[6];
    u8 f26[4];
} UnkEntry_w29_2a;

typedef struct {
    void *buf;
    u32 f4;
    u16 f8;
    u8 fa[0x3a];
} UnkCfg_w29_44;

typedef struct {
    u8 f0[0xf00];
    u8 f0f00[0x400];
    UnkEntry_w29_2a f1300[20];
    UnkCfg_w29_44 f1648;
    u16 f168c;
    u8 f168e[0x1e5c - 0x168e];
    u8 f1e5c;
} UnkStruct_02120360;

extern UnkStruct_02120360 *sWork_util_ap_scan;

#ifdef __cplusplus
}
#endif
#endif
