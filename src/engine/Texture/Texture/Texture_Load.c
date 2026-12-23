#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

extern void Texture_LoadEx(UnkStruct_Handle4 a, u32 b, u32 c, s32 d, s32 e, u32 f, u32 g);

void Texture_Load(UnkStruct_Handle4 a, u32 b, u32 c, u32 d, u32 e) {
    Texture_LoadEx(a, b, c, -1, -1, d, e);
}

#pragma thumb reset
