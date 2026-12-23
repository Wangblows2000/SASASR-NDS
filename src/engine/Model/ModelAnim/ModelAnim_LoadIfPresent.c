// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

extern u32 gResourceManager;
BOOL ResourceManager_HasResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
u32 ModelAnim_Load(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d);

u32 ModelAnim_LoadIfPresent(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d) {
    if (ResourceManager_HasResource(gResourceManager, a, b)) {
        return ModelAnim_Load(a, b, c, d);
    }
    return 0;
}

#pragma thumb reset
