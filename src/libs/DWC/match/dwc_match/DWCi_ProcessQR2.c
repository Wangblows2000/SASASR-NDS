#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xb4];
    s32 unkB4;
} UnkStruct_02092e8c;

typedef struct {
    u8 pad[0x14];
    u8 unk14;
} UnkStruct_020996c0;

void qr2_think(UnkStruct_02092e8c *p);
UnkStruct_020996c0 *DWCi_GetMatchCnt(void);

void DWCi_ProcessQR2(UnkStruct_02092e8c *p) {
    if (p != NULL) {
        qr2_think(p);
        if (p->unkB4 == 0) {
            switch (DWCi_GetMatchCnt()->unk14) {
            case 0:
            case 2:
            case 3:
                DWCi_GetMatchCnt();
                break;
            }
        }
    }
}

#pragma thumb reset
