#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_LinkedListPlttVramMan.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "libs/NitroSystem/gfd/gfdi_LinkedListVramMan.h"

#pragma thumb on

s32 NNS_GfdGetLnkPlttVramManagerWorkSize(s32 p0) {
    return ((s32)p0 << 4);
}

void NNS_GfdInitLnkPlttVramManager(s32 p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)((u8 *)&mgr_gfd_LinkedListPlttVramMan) + 0x8) = p0;
    *(u32 *)((u8 *)((u8 *)&mgr_gfd_LinkedListPlttVramMan) + 0xc) = p1;
    *(u32 *)((u8 *)((u8 *)&mgr_gfd_LinkedListPlttVramMan) + 0x10) = p2;
    ((s32 (*)())NNS_GfdResetLnkPlttVramState)(p0, p1, p2, ((u8 *)&mgr_gfd_LinkedListPlttVramMan));
    if ((s32)p3 != 0) {
        *(u32 *)((u8 *)&NNS_GfdDefaultFuncAllocPlttVram) = (u32)NNS_GfdAllocLnkPlttVram;
        *(u32 *)NNS_GfdDefaultFuncFreePlttVram = (u32)NNS_GfdFreeLnkPlttVram;
    }
}

u32 NNS_GfdAllocLnkPlttVram(u32 size, u32 is4pltt) {
    u32 sz;
    u32 addr;
    BOOL ok;
    if (size == 0) {
        sz = 8;
    } else {
        sz = (size + 7) & ~7;
    }
    if (sz >= 0x7fff8) return 0;
    if (is4pltt) {
        ok = NNSi_GfdAllocLnkVramAligned((W42VBlk **)&mgr_gfd_LinkedListPlttVramMan, (W42VBlk **)&data_02124168, &addr, sz, 8);
        if (addr + sz > 0x10000) {
            NNSi_GfdFreeLnkVram((W42VBlk **)&mgr_gfd_LinkedListPlttVramMan, (W42VBlk **)&data_02124168, addr, sz);
            return 0;
        }
    } else {
        ok = NNSi_GfdAllocLnkVramAligned((W42VBlk **)&mgr_gfd_LinkedListPlttVramMan, (W42VBlk **)&data_02124168, &addr, sz, 0x10);
    }
    if (ok) {
        return ((sz >> 3) << 16) | ((addr << 13) >> 16);
    }
    return 0;
}

s32 NNS_GfdFreeLnkPlttVram(s32 p0) {
    s32 t0 = NNSi_GfdFreeLnkVram((W42VBlk **)((u8 *)&mgr_gfd_LinkedListPlttVramMan), (W42VBlk **)((u8 *)&data_02124168), ((u32)((s32)p0 << 0x10) >> 0xd), (((u32)(0xffff0000 & (s32)p0) >> 0x10) << 3));
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

