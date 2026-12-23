// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct UnkObj_020077dc UnkObj_020077dc;
typedef struct {
    u8 pad[0x28];
    void (*fn28)(UnkObj_020077dc *, s32);
} UnkVtbl_020077dc;
struct UnkObj_020077dc {
    UnkVtbl_020077dc *vt;
};

typedef struct {
    u8 pad[0x40];
    s32 count;
    u32 pad44;
    UnkObj_020077dc **items;
} UnkStruct_020077dc;

static inline UnkObj_020077dc *at(UnkStruct_020077dc *s, s32 i) {
    return s->items[i];
}

#pragma thumb on
void Hud_NotifyMessage(UnkStruct_020077dc *s, s32 arg) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        UnkObj_020077dc *o;
        o = at(s, i);
        if (o != NULL) {
            o->vt->fn28(o, arg);
        }
    }
}
#pragma thumb reset
