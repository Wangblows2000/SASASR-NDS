#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ed5c[];
extern s32 kServerWeights_dwc_match[];
u8 *DWCi_GetMatchCnt(void);
s32 ServerBrowserCount(u32);
u32 ServerBrowserGetServer(u32, s32);
s32 SBServerGetIntValue(u32, void *, s32);
u32 DWCi_GetMathRand32(u32);
void SBServerAddIntKeyValue(u32, void *, u32);
void ServerBrowserSort(u32, u32, void *, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_RandomizeServers(void) {
    u32 acc[6];
    s32 max = 0;
    s32 sum = 0;
    s32 i;
    u32 rnd;
    if (ServerBrowserCount(F32(0x5e0)) > 1) {
        for (i = 0; i < ServerBrowserCount(F32(0x5e0)); i++) {
            s32 v = SBServerGetIntValue(ServerBrowserGetServer(F32(0x5e0), i), data_0210ed5c, -1);
            if (v > max) {
                max = v;
            }
            sum += kServerWeights_dwc_match[i];
        }
        rnd = DWCi_GetMathRand32(100);
        for (i = 0; i < ServerBrowserCount(F32(0x5e0)); i++) {
            if (i == ServerBrowserCount(F32(0x5e0)) - 1) {
                break;
            }
            acc[i] = (i > 0 ? acc[i - 1] : 0) + kServerWeights_dwc_match[i] * 100 / sum;
            if (rnd < acc[i]) {
                break;
            }
        }
        if (max < 0x7fffffff) {
            max++;
        }
        SBServerAddIntKeyValue(ServerBrowserGetServer(F32(0x5e0), i), data_0210ed5c, max);
        ServerBrowserSort(F32(0x5e0), 0, data_0210ed5c, 0);
    }
}

#pragma thumb reset
