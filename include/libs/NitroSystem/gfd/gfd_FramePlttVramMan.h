#ifndef LIBS_NITROSYSTEM_GFD_GFD_FRAMEPLTTVRAMMAN_H
#define LIBS_NITROSYSTEM_GFD_GFD_FRAMEPLTTVRAMMAN_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 s_managerState_[];

void DefaultDumpCallBack_gfd_FramePlttVramMan(void);
void NNS_GfdDumpFrmPlttVramManager(void);
void NNS_GfdDumpFrmPlttVramManagerEx(s32 p0);
void NNS_GfdInitFrmPlttVramManager(s32 p0, s32 p1);
u32 NNS_GfdAllocFrmPlttVram(u32 size, BOOL small, s32 fromHead);
s32 NNS_GfdFreeFrmPlttVram(void);
void NNS_GfdResetFrmPlttVramState(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_GFD_GFD_FRAMEPLTTVRAMMAN_H */
