/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02108134[];
void NetManager_DwcAlloc();
void NetManager_DwcFree();
s32 DWC_InitForProduction();
s32 NetManager_EnsureDwcInit();

s32 NetManager_InitDwc(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
        s32 v0;
        if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
            s32 t1 = DWC_InitForProduction(data_02108134, 0x43533350, (u32)NetManager_DwcAlloc, (u32)NetManager_DwcFree);
            if (t1 == 3) {
                *(u8 *)((u8 *)p0 + 0x2c) = 1;
            }
            *(u8 *)((u8 *)p0 + 0x2d) = 1;
            v0 = 1;
        }
        if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
            s32 v2 = v0;
            if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
                s32 t3 = DWC_InitForProduction(data_02108134, 0x43533350, (u32)NetManager_DwcAlloc, (u32)NetManager_DwcFree);
                if (t3 == 3) {
                    *(u8 *)((u8 *)p0 + 0x2c) = 1;
                }
                *(u8 *)((u8 *)p0 + 0x2d) = 1;
                v2 = 1;
            }
            if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
                NetManager_EnsureDwcInit(p0, v2);
            }
        }
    }
    return *(u8 *)((u8 *)p0 + 0x2c);
}

#pragma thumb reset
