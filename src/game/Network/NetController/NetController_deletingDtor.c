/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 NetController_vtable[];
s32 _ZdlPv();
extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_ReplacePlayerDataCallback();

s32 NetController_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)NetController_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8c0);
    if (t0 != 0) {
        _ZdlPv(t0);
    }
    s32 t1 = NetManager_GetSession(*(u32 *)data_027e018c);
    NetSession_ReplacePlayerDataCallback(t1, p0, 0, 0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
