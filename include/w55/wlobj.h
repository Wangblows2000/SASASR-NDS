#ifndef W55_WLOBJ_H
#define W55_WLOBJ_H
/* w55: large wireless object (ctor func_020437f8), singleton at data_02117838.f4. */
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct UnkStruct_wlpeer {
    struct UnkStruct_wlpeer *next[4];
    u16 f10;
    u16 f12;
    u32 f14;
} UnkStruct_wlpeer;

typedef struct {
    u32 vt;
    u32 h;               /* 0x4 */
    u32 f8;
    u32 fc;
    s32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 sub[0x31a8 - 0x3194]; /* 0x3194: member object */
    u32 f31a8;
    u8 pad31ac[3];
    u8 f31af;
    u8 f31b0;
    u8 f31b1;
    u8 f31b2;
    u8 f31b3;
    u8 f31b4;
    u8 f31b5;
    u8 f31b6;
    u8 f31b7;
    u32 f31b8;
    u32 f31bc;
    u32 f31c0;
    u8 f31c4[0x322c - 0x31c4];
    struct {
        u32 type;
        u8 pad4[0x12];
        u8 f16;
        u8 pad17[0x40 - 0x17];
    } info;              /* 0x322c */
    u8 pad326c[4];
    u32 cfg[5];          /* 0x3270 */
    u8 f3284[0x18];
    u16 f329c;
    u16 f329e[0x40];
    u8 pad331e[2];
    u32 f3320[4];
    u32 f3330;
    u32 f3334;
    u32 f3338;
    u32 f333c;
    u32 f3340;
    s32 f3344;
    u32 f3348[4];
    u8 f3358;
    u8 f3359[4];
    u8 pad335d[3];
    struct UnkStruct_wlpeer *f3360[4];
    u32 f3370;
} UnkStruct_wlobj;

typedef struct {
    u8 pad0[4];
    UnkStruct_wlobj *f4;
    u32 f8;
} UnkStruct_wlsingleton;

#ifdef __cplusplus
}
#endif
#endif
