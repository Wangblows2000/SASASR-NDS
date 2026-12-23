#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02038684_Ent {
    s32 off;
    u8 unk4[0xc];
} UnkStruct_02038684_Ent;

typedef struct UnkStruct_02038684_Sub {
    u8 unk0[0x30];
    UnkStruct_02038684_Ent ents[0x3f];
    u8 unk420[0xc];
    u32 count;          /* 0x42c */
    u8 unk430[0x8c];
    u8 data[1];         /* 0x4bc */
} UnkStruct_02038684_Sub;

typedef struct UnkStruct_02038684 {
    u8 unk0[0xc];
    u8 unkC;
    u8 unkD[0x13];
    UnkStruct_02038684_Sub *sub;  /* 0x20 */
    u8 unk24[0x18];
    u16 unk3c;
} UnkStruct_02038684;

void ModelData_SetAmbient(UnkStruct_02038684 *self, u16 v) {
    u32 i;
    if (self->unk3c != v) {
        for (i = 0; i < self->sub->count; i++) {
            s32 off = self->sub->ents[i].off;
            if (off != -1) {
                { u32 *p = (u32 *)(self->sub->data + off); *p = (*p & 0x7fff) | (v << 16) | 0x8000; }
            }
        }
        self->unk3c = v;
        self->unkC = 1;
    }
}

#pragma thumb reset
