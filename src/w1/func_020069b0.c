// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020069b0 {
    u8 unk0[0x20d];
    u8 unk20D;
    u8 unk20E[0x12a];
    u32 unk338;
    u32 unk33C;
    void *unk340;
} UnkStruct_020069b0;

extern u8 data_02114f5d;
void func_020380d0(u32 heap, void *p);
void func_020d7dd8(void);

BOOL func_020069b0(UnkStruct_020069b0 *self) {
    if (self->unk338 != 0) {
        if (self->unk20D) {
            return TRUE;
        }
        self->unk338 = 0;
        data_02114f5d = 1;
        func_020380d0(3, self->unk340);
        data_02114f5d = 0;
        self->unk340 = NULL;
        func_020d7dd8();
    }
    return FALSE;
}

#pragma thumb reset
