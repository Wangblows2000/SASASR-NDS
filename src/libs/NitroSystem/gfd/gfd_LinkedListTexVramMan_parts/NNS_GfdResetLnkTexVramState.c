// bss: 0x02124148-0x0212414c
#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_LinkedListTexVramMan.h"
#include "libs/NitroSystem/gfd/gfdi_LinkedListVramMan.h"

#pragma thumb on

/* mgr_gfd_LinkedListTexVramMan: first word of a manager struct, laid out by gen_data.py */

static inline void AddRegion(void *mgr, u32 addr, u32 size) {
    if (size != 0) NNSi_GfdAddNewFreeBlock(mgr, (u8 *)&data_02124150, addr, size);
}

#define MGR ((NNSiGfdLnkTexVramManager *)&mgr_gfd_LinkedListTexVramMan)

void NNS_GfdResetLnkTexVramState(void) {
    UnkStruct_020fe128_Tab t = data_020fe128;
    u32 half;
    u32 rem;
    u32 rest;
    u32 i;
    u32 n;
    rest = MGR->szByteFor4x4;
    half = rest >> 1;
    rem = MGR->szByte - (rest + half);
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 2) {
            if (t.e[i].size != 0 && rest != 0) {
                n = t.e[i].size;
                if (n > rest) n = rest;
                t.e[i].hi += n;
                t.e[i].size -= n;
                rest -= n;
            }
        }
    }
    t.e[1].size -= half;
    for (i = 0; i < 4; i++) {
        if (t.e[i].size != 0 && rem != 0) {
            n = t.e[i].size;
            if (n > rem) n = rem;
            t.e[i].lo += n;
            t.e[i].size -= n;
            rem -= n;
        }
    }
    NNSi_GfdInitLnkVramMan((u8 *)&mgr_gfd_LinkedListTexVramMan);
    {
    void *b = &data_0212414c;
    NNSi_GfdInitLnkVramMan(b);
    MGR->pBlockPool = (NNSiGfdLnkVramBlock *)NNSi_GfdInitLnkVramBlockPool((W42VBlk *)(u32)MGR->pWork, MGR->szByteWork >> 4);
    if (t.e[0].hi != 0) NNSi_GfdAddNewFreeBlock(b, (u8 *)&data_02124150, 0, t.e[0].hi);
    }
    if (t.e[0].lo != 0) NNSi_GfdAddNewFreeBlock((u8 *)&mgr_gfd_LinkedListTexVramMan, (u8 *)&data_02124150, t.e[0].hi, t.e[0].lo);
    if (t.e[2].hi != 0) NNSi_GfdAddNewFreeBlock((u8 *)&data_0212414c, (u8 *)&data_02124150, 0x40000, t.e[2].hi);
    AddRegion(&mgr_gfd_LinkedListTexVramMan, t.e[2].hi + 0x40000, t.e[2].lo);
    if (t.e[3].lo != 0) NNSi_GfdAddNewFreeBlock((u8 *)&mgr_gfd_LinkedListTexVramMan, (u8 *)&data_02124150, 0x60000, t.e[3].lo);
    if (t.e[1].lo != 0) NNSi_GfdAddNewFreeBlock((u8 *)&mgr_gfd_LinkedListTexVramMan, (u8 *)&data_02124150, half + 0x20000, t.e[1].lo);
    NNSi_GfdMergeAllFreeBlocks((W42VBlk **)&mgr_gfd_LinkedListTexVramMan, (W42VBlk **)&data_02124150);
    NNSi_GfdMergeAllFreeBlocks((W42VBlk **)&data_0212414c, (W42VBlk **)&data_02124150);
}

#pragma thumb reset
