#include <nitro/types.h>

typedef struct {
    u32 head;
    u32 tail;
} UnkVramMgr_020c09cc;

extern UnkVramMgr_020c09cc s_managerState_;

#pragma thumb on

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
    UnkVramMgr_020c09cc *m = &s_managerState_;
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
#pragma thumb reset
