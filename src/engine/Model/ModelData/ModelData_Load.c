#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkStruct_020383d0;

extern void ModelData_LoadEx(UnkStruct_020383d0 a, u32 b, u32 *c, BOOL hasC, UnkStruct_020383d0 d, u8 e, u8 f);

void ModelData_Load(UnkStruct_020383d0 a, u32 b, u32 c, UnkStruct_020383d0 d, u8 e, u8 f) {
    if (c != 0) {
        ModelData_LoadEx(a, b, &c, TRUE, d, e, f);
    } else {
        ModelData_LoadEx(a, b, 0, FALSE, d, e, f);
    }
}

#pragma thumb reset
