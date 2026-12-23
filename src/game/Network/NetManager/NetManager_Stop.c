/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MultibootParent_GetState();
s32 MultibootParent_Cancel();
s32 WfsShare_End();
s32 NetSession_ClearTimedMessage();

s32 NetManager_Stop(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        s32 t1 = MultibootParent_GetState(t0);
        if (t1 != 0) {
            MultibootParent_Cancel(*(u32 *)((u8 *)p0 + 0x14));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x20);
    if (t2 != 0) {
        s32 t3 = *(u32 *)((u8 *)t2 + 0x4);
        if (t3 != 0) {
            WfsShare_End(t2, t3);
        }
    }
    s32 t4 = *(u32 *)((u8 *)p0 + 0x4);
    if (t4 != 0) {
        NetSession_ClearTimedMessage(t4);
    }
    s32 t5 = *(u32 *)((u8 *)p0 + 0x28);
    if (t5 == 0) {
        return 1;
    }
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t5 + 0x10))(t5, *(u32 *)((u8 *)*(u32 *)t5 + 0x10));
    return 1;
}

#pragma thumb reset
