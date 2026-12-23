// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Hash_0203c948 {
    u32 v;
};

struct Disp_0203c948 {
    virtual void v0();
    virtual void v1();
    virtual void v2(int, int);
    u8 pad4[0xe];
    u8 f12;
};

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    void *f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
} UnkStruct_021151f0;

extern "C" {
extern UnkStruct_021151f0 sMovie;
extern u8 gHeapUseTemp;
extern Disp_0203c948 *gScreenFade;
extern char data_02107f64[];
extern char data_02107f74[];
void GX_VBlankIntr(int);
void ScreenFade_SetLevel(Disp_0203c948 *, int, int);
void ScreenFade_ApplyBlend(Disp_0203c948 *);
void Movie_VBlankHandler(void);
void OS_SetIrqFunction(int, void (*)(void));
void OS_EnableIrqMask(int);
void GX_ResetBankForTex(void);
void GX_ResetBankForTexPltt(void);
void GX_ResetBankForOBJ(void);
void GX_ResetBankForBG(void);
void GX_ResetBankForSubBG(void);
void GX_ResetBankForSubOBJ(void);
void GX_SetBankForLCDC(int);
void MIi_CpuClearFast(u32 v, void *dst, u32 size);
void GX_DisableBankForLCDC(void);
void OS_WaitVBlankIntr(void);
void GX_SetBankForSubBG(int);
u32 NameHash_FromString(Hash_0203c948 *, const char *);
void *BgScreen_Load(const char *, Hash_0203c948, int);
void BgScreen_LoadVram(void *, int);
u32 OS_GetArenaLo(int);
u32 OS_GetArenaHi(int);
u32 Mods_GetItcmSize(void);
u32 Mods_GetDtcmSize(void);
void Mods_SetItcm(u32, u32);
void Mods_SetDtcm(u32, u32);
void Movie_RunPlayback(void *);
void Heap_ResetTemp(void);
void Display_Reset(void *);
extern void *gDisplay;

void Movie_Play(void *arg, u8 mode) {
    Hash_0203c948 h;
    u32 lo;
    u32 sz3;
    u32 sz4;
    u16 ime;
    sMovie.f24 = 0;
    sMovie.f28 = 0;
    sMovie.f2c = 0;
    sMovie.f30 = 0;
    sMovie.f4 = 0;
    sMovie.f20 = 0;
    sMovie.f1c = 0;
    sMovie.f18 = 0;
    sMovie.f1 = 0;
    sMovie.f0 = 0;
    sMovie.f10 = 0;
    sMovie.fc = 0;
    sMovie.f8 = 0;
    gHeapUseTemp = 1;
    GX_VBlankIntr(0);
    sMovie.f0 = mode;
    gScreenFade->f12 = 1;
    ScreenFade_SetLevel(gScreenFade, 0x7fff, 0x1f);
    gScreenFade->v2(1, 0);
    ScreenFade_ApplyBlend(gScreenFade);
    OS_SetIrqFunction(1, Movie_VBlankHandler);
    OS_EnableIrqMask(1);
    ime = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    GX_VBlankIntr(1);
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
    GX_ResetBankForOBJ();
    GX_ResetBankForBG();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0xc0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    GX_SetBankForLCDC(0x1ff);
    OS_WaitVBlankIntr();
    GX_SetBankForSubBG(0x80);
    *(vu16 *)0x0400100e &= ~3;
    *(vu16 *)0x0400100e &= 0xffbf;
    h.v = NameHash_FromString(&h, data_02107f64);
    sMovie.f14 = BgScreen_Load(data_02107f74, h, 2);
    BgScreen_LoadVram(sMovie.f14, 3);
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffffe0ff) | 0x800;
    lo = OS_GetArenaLo(3);
    sz3 = OS_GetArenaHi(3) - lo;
    if (sz3 > Mods_GetItcmSize()) sz3 = Mods_GetItcmSize();
    lo = OS_GetArenaLo(4);
    sz4 = OS_GetArenaHi(4) - lo;
    if (sz4 > Mods_GetDtcmSize()) sz4 = Mods_GetDtcmSize();
    Mods_SetItcm(OS_GetArenaLo(3), sz3);
    Mods_SetDtcm(OS_GetArenaLo(4), sz4);
    Movie_RunPlayback(arg);
    ScreenFade_SetLevel(gScreenFade, 0x7fff, 0x1f);
    gHeapUseTemp = 0;
    Heap_ResetTemp();
    Display_Reset(gDisplay);
}
}

#pragma thumb reset
