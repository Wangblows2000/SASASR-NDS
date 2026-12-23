/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DefaultDumpCallBack_gfd_FramePlttVramMan();
s32 NNS_GfdDumpFrmPlttVramManagerEx();

void NNS_GfdDumpFrmPlttVramManager(void) {
    NNS_GfdDumpFrmPlttVramManagerEx((u32)DefaultDumpCallBack_gfd_FramePlttVramMan);
}

#pragma thumb reset
