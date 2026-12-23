// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Movie/Movie.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Memory/Heap.h"
#include "engine/Sprite/BgScreen.h"
#include "engine/Sprite/SpriteLoader.h"
#include "libs/Mobiclip/Mods/mods_fastmem.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_arena.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#else
#define DC_VRAM_RANGE(addr, size) ((void *)(addr))
#endif

typedef struct UnkStruct_021151f0_Movie_Play UnkStruct_021151f0_Movie_Play;

struct UnkStruct_021151f0_Movie_Play {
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
};

#pragma thumb on

struct Disp_0203c948 {
    virtual void v0();
    virtual void v1();
    virtual void v2(int, int);
    u8 pad4[0xe];
    u8 f12;
};

extern "C" {

void Movie_Play(void *arg, u8 mode) {
    NameHash h;
    u32 lo;
    u32 sz3;
    u32 sz4;
    u16 ime;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f24 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f28 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f2c = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f30 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f4 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f20 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f1c = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f18 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f1 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f0 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f10 = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).fc = 0;
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f8 = 0;
    gHeapUseTemp = 1;
    GX_VBlankIntr(0);
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f0 = mode;
    (*(Disp_0203c948 * *)&gScreenFade)->f12 = 1;
    ((void (*)(Disp_0203c948 *, int, int))ScreenFade_SetLevel)((*(Disp_0203c948 * *)&gScreenFade), 0x7fff, 0x1f);
    (*(Disp_0203c948 * *)&gScreenFade)->v2(1, 0);
    ((void (*)(Disp_0203c948 *))ScreenFade_ApplyBlend)((*(Disp_0203c948 * *)&gScreenFade));
    ((void (*)(int, void (*)()))OS_SetIrqFunction)(1, Movie_VBlankHandler);
    ((void (*)(int))OS_EnableIrqMask)(1);
    ime = *(vu16 *)DSREG(0x04000208);
    *(vu16 *)DSREG(0x04000208) = 1;
    GX_VBlankIntr(1);
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
    GX_ResetBankForOBJ();
    GX_ResetBankForBG();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_SetBankForLCDC(0x1ff);
#ifdef PLATFORM_DC
    dc_vram_clear_all();
    dc_vram_clear_palettes();
#else
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
#endif
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0xc0, DC_VRAM_RANGE(0x07000000, 0x400), 0x400);
#ifndef PLATFORM_DC
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
#endif
    MIi_CpuClearFast(0xc0, DC_VRAM_RANGE(0x07000400, 0x400), 0x400);
#ifndef PLATFORM_DC
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
#endif
    GX_SetBankForLCDC(0x1ff);
    OS_WaitVBlankIntr();
#ifndef PLATFORM_DC /* the lower screen with the logo of the game is not shown, and there is no decoder */
    GX_SetBankForSubBG(0x80);
    *(vu16 *)DSREG(0x0400100e) &= ~3;
    *(vu16 *)DSREG(0x0400100e) &= 0xffbf;
    h.hash = NameHash_FromString(&h, (const s8 *)data_02107f64);
    (*(UnkStruct_021151f0_Movie_Play *)&sMovie).f14 = BgScreen_Load(data_02107f74, h, 2);
    BgScreen_LoadVram((UnkStruct_0203d52c *)(*(UnkStruct_021151f0_Movie_Play *)&sMovie).f14, 3);
    *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & 0xffffe0ff) | 0x800;
    lo = ((u32 (*)(int))OS_GetArenaLo)(3);
    sz3 = ((u32 (*)(int))OS_GetArenaHi)(3) - lo;
    if (sz3 > Mods_GetItcmSize()) sz3 = Mods_GetItcmSize();
    lo = ((u32 (*)(int))OS_GetArenaLo)(4);
    sz4 = ((u32 (*)(int))OS_GetArenaHi)(4) - lo;
    if (sz4 > Mods_GetDtcmSize()) sz4 = Mods_GetDtcmSize();
    Mods_SetItcm(((u32 (*)(int))OS_GetArenaLo)(3), sz3);
    Mods_SetDtcm(((u32 (*)(int))OS_GetArenaLo)(4), sz4);
#endif
    Movie_RunPlayback((const char *)arg);
    ((void (*)(Disp_0203c948 *, int, int))ScreenFade_SetLevel)((*(Disp_0203c948 * *)&gScreenFade), 0x7fff, 0x1f);
    gHeapUseTemp = 0;
    Heap_ResetTemp();
    Display_Reset((Display *)(*(void * *)&gDisplay));
}
}

#pragma thumb reset
