#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ec44[];
extern u8 data_0210ed5c[];
u8 *DWCi_GetMatchCnt(void);
s32 ServerBrowserCount(u32);
u32 ServerBrowserGetServer(u32, s32);
u32 SBServerGetIntValue(u32, void *, s32);
void *DWCi_NodeInfoList_GetByProfileId(u32);
void ServerBrowserRemoveServer(u32, u32);
u32 DWCi_GetMathRand32(u32);
void SBServerAddIntKeyValue(u32, void *, u32);
void ServerBrowserSort(u32, u32, void *, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_EvaluateServers(BOOL a0) {
    BOOL changed = FALSE;
    s32 i = 0;
    for (; i < ServerBrowserCount(F32(0x5e0)); i++) {
        u32 h = ServerBrowserGetServer(F32(0x5e0), i);
        if (F8(0x15) == 0) {
            BOOL removed;
            u32 key = SBServerGetIntValue(h, data_0210ec44, 0);
            removed = FALSE;
            if (DWCi_NodeInfoList_GetByProfileId(key) != NULL) {
                ServerBrowserRemoveServer(F32(0x5e0), h);
                i--;
                removed = TRUE;
            }
            if (removed) {
                continue;
            }
        }
        if (F32(0x780) != 0) {
            s32 n = ((s32(*)(s32, u32))F32(0x780))(i, F32(0x784));
            if (n > 0) {
                if (n > 0x7fffff) {
                    n = 0x7fffff;
                }
                SBServerAddIntKeyValue(h, data_0210ed5c, DWCi_GetMathRand32(0x100) | (n << 8));
            } else {
                ServerBrowserRemoveServer(F32(0x5e0), h);
                i--;
                changed = TRUE;
            }
        } else {
            SBServerAddIntKeyValue(h, data_0210ed5c, DWCi_GetMathRand32(0x80));
        }
    }
    if (a0 && ServerBrowserCount(F32(0x5e0)) != 0) {
        ServerBrowserSort(F32(0x5e0), 0, data_0210ed5c, 0);
    }
    if (changed && ServerBrowserCount(F32(0x5e0)) == 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
