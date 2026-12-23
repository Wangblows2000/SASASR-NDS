#ifndef W55_WLHOST_H
#define W55_WLHOST_H
/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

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
    s32 f31ac;
    s32 f31b0;
    s32 f31b4;
    u32 f31b8;
    u32 f31bc;
    u32 f31c0;
    u32 f31c4;
    u32 f31c8;
    u32 f31cc;
    u8 f31d0;
    u8 f31d1;
    u8 f31d2;
    u8 f31d3;
    u8 f31d4;
    u8 f31d5;
    u8 f31d6;
    u8 f31d7;
    u8 f31d8;
    u8 pad31d9[3];
    u32 f31dc;
} UnkStruct_wlhost;

extern UnkStruct_wlhost *gWirelessHostLink;

void NetEventQueue_PushSimple(u32 q, s32 code);

static inline void LatchHostError(UnkStruct_wlhost *p, u32 code) {
    if (p->f31a8 == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple(p->fc, 0xf);
            p->f31a8 = code;
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
#endif
