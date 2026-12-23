/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptManager_LoadAsset();
s32 ScriptManager_IsAssetLoading();

s32 Script_LoadAsset(u8 *p0, u8 *p1) {
    if (*(u8 *)((u8 *)p1 + 0x4) != 0) {
        ScriptManager_LoadAsset(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), 1);
    }
    s32 t0 = *(u32 *)((u8 *)p1 + 0x10);
    s32 v1 = t0;
    if (t0 > 1) {
        s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4);
        s32 t3 = *(u32 *)((u8 *)p1 + 0xc);
        s32 v4 = t2;
        if (t2 == 1) {
            s32 t5 = ScriptManager_IsAssetLoading(*(u32 *)t3, t3);
            s32 v6 = t5;
            if (t5 != 0) {
                *(u32 *)((u8 *)p0 + 0x24) = 2;
                v6 = 2;
            }
            v4 = v6;
        }
        v1 = v4;
    }
    return v1;
}

#pragma thumb reset
