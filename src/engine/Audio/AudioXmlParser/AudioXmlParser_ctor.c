#include <nitro/types.h>

#pragma thumb on

typedef struct UnkSlot_020567e8 {
    u8 used;
    u8 pad[0x7f];
} UnkSlot_020567e8;

typedef struct UnkObj_020567e8 {
    void *vtbl;                    /* 0x000 */
    u8 pad4[0x80];
    s32 f84;                       /* 0x084 */
    s32 f88;                       /* 0x088 */
    UnkSlot_020567e8 slots[12];    /* 0x08c */
    s32 ids[12];                   /* 0x68c */
    u8 b6bc;                       /* 0x6bc */
} UnkObj_020567e8;

extern u8 AudioXmlParser_vtable[];

void AudioXmlParser_ctor(UnkObj_020567e8 *o) {
    s32 i;
    o->vtbl = AudioXmlParser_vtable;
    o->f84 = 0;
    o->f88 = 0;
    for (i = 0; i < 12; i++) {
        o->slots[i].used = 0;
        o->ids[i] = -1;
    }
    o->b6bc = 0;
}

#pragma thumb reset
