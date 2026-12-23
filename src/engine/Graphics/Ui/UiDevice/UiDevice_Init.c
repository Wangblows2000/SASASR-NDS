// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} UnkOam_02068fc8;
typedef struct {
    u32 f0;
    void *f4;
    void *f8;
} UnkRes_02068fc8;
extern u32 GXi_DmaId;
extern UnkOam_02068fc8 sSubScreenOam[128];
extern UnkRes_02068fc8 gUiDevice;
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 x);
void GX_ResetBankForTexPltt(void);
void GX_ResetBankForTex(void);
void GX_ResetBankForBG(void);
void GX_ResetBankForOBJ(void);
void GX_ResetBankForSubBG(void);
void GX_ResetBankForSubOBJ(void);
void GX_ResetBankForBGExtPltt(void);
void GX_ResetBankForOBJExtPltt(void);
void GX_ResetBankForSubBGExtPltt(void);
void GX_ResetBankForSubOBJExtPltt(void);
void GX_SetBankForLCDC(u32 x);
void MIi_DmaFill32(u32 dma, u32 dst, u32 val, u32 size, BOOL f);
void GX_DisableBankForLCDC(void);
void DC_FlushRange(void *p, u32 size);
void GXS_LoadOAM(const void *src, u32 off, u32 size);
void GX_SetBankForTex(u32 x);
void GX_SetBankForTexPltt(u32 x);
void *GX_GetSizeOfTex(void);
void *GX_GetSizeOfTexPltt(void);
void Heap_Push(s32 x);
void Heap_Pop(void);
u32 NNS_GfdGetLnkTexVramManagerWorkSize(u32 x);
u32 NNS_GfdGetLnkPlttVramManagerWorkSize(s16 x);
void *_Znam(u32 size);
void NNS_GfdInitLnkTexVramManager(void *dst, u32 off, void *src, u32 size, BOOL f);
void NNS_GfdInitLnkPlttVramManager(void *dst, void *src, u32 size, BOOL f);
#pragma thumb on
/* The parameters are not real: the only caller (UiRenderer_Init) passes nothing.
 * The dead write to the stack parameter p4 emits no code, but it makes CW
 * rematerialise constants (0x400 >> 2, 1 + 0xff) instead of sharing them in r4. */
void UiDevice_Init(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4) {

    s32 irq;
    s32 i;
    s32 x;
    s32 y;
    s32 n;
    void *dst;
    u32 size;
    u32 len;
    u32 dma;
    *(u32 *)&p4 = 0;
    len = 0;
    irq = OS_DisableInterrupts();
    GX_ResetBankForTexPltt();
    GX_ResetBankForTex();
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    GX_SetBankForLCDC(0x1ff);
    dma = GXi_DmaId > 3 ? (u32)-1 : GXi_DmaId;
    n = 0;
    MIi_DmaFill32(dma, 0x06800000, 0, 0xa4000, TRUE);
    GX_DisableBankForLCDC();
    OS_RestoreInterrupts(irq);
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x60) | 0x20;
    for (i = 0; i < 0x80; i++) {
        sSubScreenOam[i].attr01 = 0;
        *(u32 *)&sSubScreenOam[i].attr2 = 0;
    }
    for (y = 0; y < 0xc0; y += 0x40) {
        for (x = 0; x < 0x100; x += 0x40) {
            sSubScreenOam[n].attr01 = ((u32)(x << 23) >> 7) | ((y & 0xff) | 0xc0000c00);
            sSubScreenOam[n].attr2 = (u16)(0xf000 | ((x / 8) + (y / 8) * 32));
            n++;
        }
    }
    size = 0x400;
    DC_FlushRange(sSubScreenOam, size);
    GXS_LoadOAM(sSubScreenOam, 0, size);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x70);
    dst = GX_GetSizeOfTex();
    Heap_Push(2);
    len = NNS_GfdGetLnkTexVramManagerWorkSize(size >> 2);
    if (gUiDevice.f8 == 0) {
        gUiDevice.f8 = _Znam(len);
    }
    NNS_GfdInitLnkTexVramManager(dst, 0, gUiDevice.f8, len, TRUE);
    dst = GX_GetSizeOfTexPltt();
    len = NNS_GfdGetLnkPlttVramManagerWorkSize(0x100);
    {
        void *buf = gUiDevice.f4;
        if (buf == 0) {
            buf = _Znam(len);
            gUiDevice.f4 = buf;
        }
        NNS_GfdInitLnkPlttVramManager(dst, buf, len, TRUE);
    }
    Heap_Pop();
}
#pragma thumb reset
