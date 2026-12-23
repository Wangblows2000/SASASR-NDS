#include <nitro/types.h>
#include "w9/sub20.h"

#pragma thumb on

extern u8 kGxCommandParamCount[];

typedef struct UnkStruct_02038b14 {
    u8 unk0[0xc];
    u8 unkC;
    u8 unkD[0x13];
    W9Sub20 *sub;
} UnkStruct_02038b14;

void ModelData_SetPolygonId(UnkStruct_02038b14 *self, u32 id) {
    W9Sub20 *sub = self->sub;
    u32 *p = (u32 *)sub->data;
    u32 *end = (u32 *)((u8 *)p + (sub->dataSize & ~3));
    u32 v = id << 24;
    while (p < end) {
        u32 cmd = *p++;
        s32 i;
        for (i = 3; i >= 0; i--) {
            u32 op;
            if (p >= end) break;
            op = cmd & 0x7f;
            cmd >>= 8;
            if (op == 0x29) {
                *p = (*p & 0xc0ffffff) | v;
                self->unkC = 1;
            }
            p += kGxCommandParamCount[op];
        }
    }
}

#pragma thumb reset
