#include <nitro/types.h>

typedef struct {
    u8 f0;
    u8 swapped; /* 0x01 */
    u8 pending; /* 0x02 */
} UnkStruct_02114fcc;

extern u8 OS_IRQTable[];
extern void *gScreenFade;
extern void *gTextureSetupQueue;
extern UnkStruct_02114fcc gDisplayState;

void ScreenFade_ApplyBlend(void *p);
void OS_SpinWaitSysCycles(u32 cycles);
void UiVramQueue_Upload(void);
void TextureSetupQueue_Update(void *p);
void GX_ResetBankForSubBG(void);
void GX_ResetBankForSubOBJ(void);
void GX_SetBankForSubOBJ(s32 v);
void GX_SetBankForSubBG(s32 v);
void GX_SetBankForLCDC(s32 v);
void GX_SetGraphicsMode(s32 a, s32 b, s32 c);
void GXS_SetGraphicsMode(s32 a);

#define REG_VCOUNT     (*(vu16 *)0x04000006)
#define REG_DISP3DCNT  (*(vu32 *)0x04000600)
#define REG_POWCNT     (*(vu16 *)0x04000304)
#define REG_DISPCAPCNT (*(vu32 *)0x04000064)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_DB_BG2CNT  (*(vu16 *)0x0400100c)

#pragma thumb on

static inline s32 GetVCount_020390d4(void)
{
    return REG_VCOUNT;
}

void Display_OnVBlankDualScreen(void)
{
    if (gScreenFade != NULL) {
        ScreenFade_ApplyBlend(gScreenFade);
    }
    while (GetVCount_020390d4() <= 0xc1) {
        OS_SpinWaitSysCycles(0x188);
    }
    UiVramQueue_Upload();
    if (gTextureSetupQueue != NULL) {
        TextureSetupQueue_Update(gTextureSetupQueue);
    }
    if (!(REG_DISP3DCNT & 0x08000000) && gDisplayState.pending) {
        if (gDisplayState.swapped) {
            REG_POWCNT = (u16)(REG_POWCNT & ~0x8000);
            GX_ResetBankForSubBG();
            GX_SetBankForSubOBJ(8);
            GX_SetBankForLCDC(4);
            REG_DISPCAPCNT = 0x81320010;
            GX_SetGraphicsMode(0xa, 0, 1);
            GXS_SetGraphicsMode(5);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1000;
        } else {
            REG_POWCNT = (u16)(REG_POWCNT | 0x8000);
            GX_ResetBankForSubOBJ();
            GX_SetBankForSubBG(4);
            GX_SetBankForLCDC(8);
            REG_DISPCAPCNT = 0x81330010;
            GX_SetGraphicsMode(0xe, 0, 1);
            GXS_SetGraphicsMode(5);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x400;
            REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & 0x43) | 0x4084);
            REG_DB_BG2CNT = (u16)(REG_DB_BG2CNT & ~3);
            REG_DB_BG2CNT = (u16)(REG_DB_BG2CNT & 0xffbf);
        }
        gDisplayState.swapped = !gDisplayState.swapped;
        gDisplayState.pending = 0;
    }
    *(vu32 *)((u32)OS_IRQTable + 0x3ff8) |= 1;
}

#pragma thumb reset
