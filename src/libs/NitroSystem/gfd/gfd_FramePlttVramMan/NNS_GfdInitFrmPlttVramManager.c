/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 s_managerState_[];
s32 NNS_GfdResetFrmPlttVramState();
void NNS_GfdAllocFrmPlttVram();
extern u8 NNS_GfdDefaultFuncAllocPlttVram[];
void NNS_GfdFreeFrmPlttVram();
extern u8 NNS_GfdDefaultFuncFreePlttVram[];

void NNS_GfdInitFrmPlttVramManager(s32 p0, s32 p1) {
    *(u32 *)((u8 *)s_managerState_ + 0x8) = p0;
    NNS_GfdResetFrmPlttVramState(p0, s_managerState_);
    if ((s32)p1 != 0) {
        *(u32 *)NNS_GfdDefaultFuncAllocPlttVram = (u32)NNS_GfdAllocFrmPlttVram;
        *(u32 *)NNS_GfdDefaultFuncFreePlttVram = (u32)NNS_GfdFreeFrmPlttVram;
    }
}

#pragma thumb reset
