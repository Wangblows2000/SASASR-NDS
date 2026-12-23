// bss: 0x02124164-0x02124168
#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_LinkedListPlttVramMan.h"
#include "libs/NitroSystem/gfd/gfdi_LinkedListVramMan.h"

#pragma thumb on

/* mgr_gfd_LinkedListPlttVramMan: first word of a manager struct, laid out by gen_data.py */

#define MGR ((NNSiGfdLnkPlttVramManager *)&mgr_gfd_LinkedListPlttVramMan)

void NNS_GfdResetLnkPlttVramState(void) {
    MGR->pBlockPool = (NNSiGfdLnkVramBlock *)NNSi_GfdInitLnkVramBlockPool((W42VBlk *)(u32)MGR->pWork, MGR->szByteWork >> 4);
    NNSi_GfdInitLnkVramMan((u8 *)&mgr_gfd_LinkedListPlttVramMan);
    NNSi_GfdAddNewFreeBlock((u8 *)&mgr_gfd_LinkedListPlttVramMan, (u8 *)&data_02124168, 0, MGR->szByte);
    NNSi_GfdMergeAllFreeBlocks((W42VBlk **)&mgr_gfd_LinkedListPlttVramMan, (W42VBlk **)&data_02124168);
}

#pragma thumb reset
