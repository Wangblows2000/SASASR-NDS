#include <nitro/types.h>
#include <w55/wlerr.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 code;
    u16 type;
    u8 pad6[0x1c - 6];
    u8 data[0x70];
} UnkMsg_020465d8;

void MI_CpuCopy8(const void *src, void *dst, u32 n);

void WirelessClientLink_OnIndication(UnkMsg_020465d8 *m) {
    UnkStruct_wlchild *p = gWirelessClientLink;
    LatchError(p, m->code);
    switch (m->type) {
    case 0x16:
        LatchError(p, 8);
        break;
    case 0x10:
        MI_CpuCopy8(m->data, p->f31bc, 0x70);
        break;
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x17:
        break;
    }
}

#pragma thumb reset
