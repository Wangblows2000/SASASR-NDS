#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_LinkedListTexVramMan.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "libs/NitroSystem/gfd/gfdi_LinkedListVramMan.h"

#pragma thumb on

void NNS_GfdDumpLnkTexVramManagerEx(s32 p0, s32 p1, s32 p2) {
    if ((s32)p0 != 0) {
        ((s32 (*)())NNSi_GfdDumpLnkVramManFreeListInfo)(*(u32 *)((u8 *)&mgr_gfd_LinkedListTexVramMan), p0, p2, p0);
    }
    if (*(u32 *)((u8 *)((u8 *)&mgr_gfd_LinkedListTexVramMan) + 0x10) != 0) {
        if ((s32)p1 != 0) {
            ((s32 (*)())NNSi_GfdDumpLnkVramManFreeListInfo)(*(u32 *)((u8 *)((u8 *)&mgr_gfd_LinkedListTexVramMan) + 0x4), p1, p2);
        }
    }
}

s32 NNS_GfdGetLnkTexVramManagerWorkSize(s32 p0) {
    return ((s32)p0 << 4);
}

void NNS_GfdInitLnkTexVramManager(u32 a, u32 b, u32 c, u32 d, BOOL useDefault) {
    (*(NNSiGfdLnkTexVramManager *)&mgr_gfd_LinkedListTexVramMan).szByte = a;
    (*(NNSiGfdLnkTexVramManager *)&mgr_gfd_LinkedListTexVramMan).szByteFor4x4 = b;
    (*(NNSiGfdLnkTexVramManager *)&mgr_gfd_LinkedListTexVramMan).pWork = (void *)c;
    (*(NNSiGfdLnkTexVramManager *)&mgr_gfd_LinkedListTexVramMan).szByteWork = d;
    NNS_GfdResetLnkTexVramState();
    if (useDefault) {
        NNS_GfdDefaultFuncAllocTexVram = (void *)NNS_GfdAllocLnkTexVram;
        NNS_GfdDefaultFuncFreeTexVram = (void *)NNS_GfdFreeLnkTexVram;
    }
}
#pragma thumb reset

