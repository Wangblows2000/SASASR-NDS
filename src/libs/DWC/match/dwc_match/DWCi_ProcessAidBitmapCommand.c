/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_IsServerMyself();
s32 DWCi_GetMatchCnt();
s32 DWCi_NodeInfoList_GetHost();
s32 DWCi_CloseConnectionsNotInBitmap();

void DWCi_ProcessAidBitmapCommand(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t3 = DWC_IsServerMyself();
    if (t3 == 0) {
        s32 t4 = DWCi_GetMatchCnt();
        s32 t5 = *(u32 *)((u8 *)t4 + 0x7c8);
        if (t2 == t5) {
            s32 t6 = DWCi_NodeInfoList_GetHost(t5, 0x7c8);
            if (t6 != 0) {
                if (*(u32 *)t6 == t0) {
                    DWCi_CloseConnectionsNotInBitmap(t1);
                }
            }
        }
    }
}

#pragma thumb reset
