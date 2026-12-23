// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0200610c {
    u8 unk0[0x20c];
    u8 unk20C;
    vu8 unk20D;
} UnkStruct_0200610c;

BOOL SaveCard_ReadAsync(UnkStruct_0200610c *self, void *buf, u32 a, u32 size);

BOOL SaveCard_Probe(UnkStruct_0200610c *self) {
    u32 buf;
    if (!self->unk20C || self->unk20D) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync(self, &buf, 0, 4)) {
        return FALSE;
    }
    while (self->unk20D != 0) {
    }
    return TRUE;
}

#pragma thumb reset
