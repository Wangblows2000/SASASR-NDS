/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sFireworkResources[];
s32 _ZdaPv();
extern u8 gAssetCache[];
s32 AssetCache_Release();

void FireworkQuad_FreeResources(void) {
    if (*(u32 *)((u8 *)sFireworkResources + 0x4) != 0) {
        _ZdaPv(*(u32 *)sFireworkResources);
        s32 t0 = *(u32 *)((u8 *)sFireworkResources + 0x4);
        if (t0 != 0) {
            AssetCache_Release(*(u32 *)gAssetCache, t0);
        }
        *(u32 *)((u8 *)sFireworkResources + 0x4) = 0;
    }
}

#pragma thumb reset
