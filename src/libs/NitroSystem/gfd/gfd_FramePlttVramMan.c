#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_FramePlttVramMan.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Graphics/Ui/UiTextureList.h"

typedef struct UnkVramMgr_020c09cc UnkVramMgr_020c09cc;

struct UnkVramMgr_020c09cc {
    u32 head;
    u32 tail;
};

#pragma thumb on

void DefaultDumpCallBack_gfd_FramePlttVramMan(void) {
}

void NNS_GfdDumpFrmPlttVramManager(void) {
    NNS_GfdDumpFrmPlttVramManagerEx((u32)DefaultDumpCallBack_gfd_FramePlttVramMan);
}

void NNS_GfdDumpFrmPlttVramManagerEx(s32 p0) {
    u32 t0 = *(u32 *)((u8 *)s_managerState_ + 0x4);
    u32 t1 = *(u32 *)s_managerState_;
    u32 t2 = *(u32 *)((u8 *)s_managerState_ + 0x8);
    ((s32 (*)())(s32)p0)(t1, t0, (t0 - t1), t2);
}

void NNS_GfdInitFrmPlttVramManager(s32 p0, s32 p1) {
    *(u32 *)((u8 *)s_managerState_ + 0x8) = p0;
    ((s32 (*)())NNS_GfdResetFrmPlttVramState)(p0, s_managerState_);
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)&NNS_GfdDefaultFuncAllocPlttVram) = (u32)NNS_GfdAllocFrmPlttVram;
        *(u32 *)NNS_GfdDefaultFuncFreePlttVram = (u32)NNS_GfdFreeFrmPlttVram;
    }
}

static inline BOOL AllocHead_020c09cc(UnkVramMgr_020c09cc *m, u32 *pAddr, u32 size, BOOL small)
{
    u32 h = m->head;
    u32 pad;
    u32 need;
    u32 end;

    if (small) {
        pad = (8 - (h & 7)) & 7;
    } else {
        pad = (16 - (h & 15)) & 15;
    }

    need = size + pad;
    if (m->tail - h >= need) {
        end = h + need;
        if (small) {
            if (end > 0x10000)
                return FALSE;
        }
        *pAddr = h + pad;
        m->head += need;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL AllocTail_020c09cc(UnkVramMgr_020c09cc *m, u32 *pAddr, u32 size, BOOL small)
{
    u32 t = m->tail;
    u32 need;
    if (t >= size) {
        u32 e = t - size;
        u32 pad = small ? e & 7 : e & 15;
        need = size + pad;
        if (t - m->head >= need) {
            if (small) {
                if (t > 0x10000)
                    return FALSE;
            }
            m->tail -= need;
            *pAddr = m->tail;
            return TRUE;
        }
    }
    return FALSE;
}

static inline u32 Round_020c09cc(u32 size)
{
    if (size == 0)
        return 8;
    return (size + 7) & ~7;
}

static inline u32 MakeKey_020c09cc(u32 addr, u32 size)
{
    return ((size >> 3) << 16) | ((addr >> 3) & 0xffff);
}

u32 NNS_GfdAllocFrmPlttVram(u32 size, BOOL small, s32 fromHead) {
    BOOL ok;
    UnkVramMgr_020c09cc *m = (UnkVramMgr_020c09cc *)&s_managerState_;
    u32 addr = 0;

    size = Round_020c09cc(size);
    if (size >= 0x7fff8)
        return 0;
    if (fromHead == 1)
        ok = AllocHead_020c09cc(m, &addr, size, small);
    else
        ok = AllocTail_020c09cc(m, &addr, size, small);
    if (ok)
        return MakeKey_020c09cc(addr, size);
    return 0;
}

s32 NNS_GfdFreeFrmPlttVram(void) {
    return 0;
}

void NNS_GfdResetFrmPlttVramState(void) {
    *(u32 *)s_managerState_ = 0;
    *(u32 *)((u8 *)s_managerState_ + 0x4) = *(u32 *)((u8 *)s_managerState_ + 0x8);
}

#pragma thumb reset

