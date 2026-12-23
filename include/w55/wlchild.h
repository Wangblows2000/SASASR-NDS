#ifndef W55_WLCHILD_H
#define W55_WLCHILD_H
/* w55: child-side wireless object (ctor WirelessClientLink_ctor), singleton gWirelessClientLink. */
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8[0xc0];
} UnkStruct_wlbss;

typedef struct {
    u32 vt;
    u32 h;
    u32 f8;
    u32 fc;
    s32 f10;
    u8 pad14[0x3190 - 0x14];
    u32 f3190;
    u8 sub[0x31a8 - 0x3194];
    u32 f31a8;
    u32 f31ac;
    u32 f31b0;
    u32 f31b4;
    u32 f31b8;
    u8 f31bc[0x70];
    u8 f322c;
    u8 pad322d[3];
    UnkStruct_wlbss buf[16];
    UnkStruct_wlbss *ptrs[16];
    u32 f3ef0;
    u8 pad3ef4[8];
    u32 f3efc;
    u32 f3f00;
    u32 f3f04;
    u32 f3f08;
    u32 f3f0c;
    u16 f3f10;
    u8 f3f12;
    u8 f3f13;
    u8 f3f14;
    u8 f3f15;
    u8 f3f16;
    u8 f3f17;
    u8 f3f18;
    u8 f3f19;
} UnkStruct_wlchild;

extern UnkStruct_wlchild *gWirelessClientLink;

#ifdef __cplusplus
}
#endif
#endif
