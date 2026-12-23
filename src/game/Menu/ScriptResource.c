#include <nitro/types.h>
#include "game/Menu/ScriptResource.h"
#include "engine/Memory/Heap.h"
#include "game/Menu/ScriptManager.h"

#pragma thumb on

void Script_UnloadAsset(s32 p0, u8 *p1) {
    ScriptManager_UnloadAsset((const char *)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc)));
    ((s32 (*)())Heap_unk_02038008)(0, 3, 0, 0);
}

void Script_unk_02055910(void) {
}

void Script_unk_02055914(void) {
}

s32 Script_LoadAsset(u8 *p0, u8 *p1) {
    if (*(u8 *)((u8 *)p1 + 0x4) != 0) {
        ScriptManager_LoadAsset((const char *)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc)), 1);
    }
    s32 t0 = *(u32 *)((u8 *)p1 + 0x10);
    s32 v1 = t0;
    if (t0 > 1) {
        s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4);
        s32 t3 = *(u32 *)((u8 *)p1 + 0xc);
        s32 v4 = t2;
        if (t2 == 1) {
            s32 t5 = ((s32 (*)())ScriptManager_IsAssetLoading)(*(u32 *)t3, t3);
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

void Script_unk_0205594c(void) {
}

void Script_unk_02055950(void) {
}

void Script_unk_02055954(void) {
}

void Script_unk_02055958(void) {
}

void Script_unk_0205595c(void) {
}

void Script_unk_02055960(void) {
}

#pragma thumb reset

