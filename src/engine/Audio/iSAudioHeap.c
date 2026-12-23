#include <nitro/types.h>
#include "engine/Audio/iSAudioHeap.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/AudioUtil.h"
#include "game/Racer/Racer.h"

#pragma thumb on

s32 iSAudioHeap_ctorWithMemory(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)p0 = (u32)iSAudioHeap_vtable;
    s32 t0 = *(u8 *)((u8 *)p0 + 0x34);
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0x8) = p2;
    if (t0 == 1) {
        Debug_Printf(data_021090cc, ((u8 *)p0 + 0x10));
    } else {
        *(u32 *)((u8 *)p0 + 0xc) = p1;
    }
    ((s32 (*)())AudioUtil_StrNCpy)(((u8 *)p0 + 0x10), p3, 0x20);
    s32 t1 = ((s32 (*)())Audio_HashString)(((u8 *)p0 + 0x10));
    *(u32 *)((u8 *)p0 + 0x30) = t1;
    *(u8 *)((u8 *)p0 + 0x34) = 0;
    return (s32)p0;
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

iSAudioHeap *iSAudioHeap_ctor(iSAudioHeap *o, const char *name) {
    o->vtable = (void **)iSAudioHeap_vtable;
    o->base = 0;
    o->size = 0;
    if (o->isLocked == 1) {
        Debug_Printf(data_021090cc, o->name);
    } else {
        o->current = 0;
    }
    ((void (*)(char *, const char *, s32))AudioUtil_StrNCpy)(o->name, name, 0x20);
    o->id = ((s32 (*)(char *))Audio_HashString)(o->name);
    o->isLocked = 0;
    return o;
}

void iSAudioHeap_dtor(void) {
}

s32 _ZdlPv();

s32 iSAudioHeap_deletingDtor(s32 p0) {
    _ZdlPv();
    return (s32)p0;
}

s32 iSAudioHeap_SetMemory(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x34);
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0x8) = p2;
    if (t0 == 1) {
        Debug_Printf(data_021090cc, ((u8 *)p0 + 0x10), p2, ((u8 *)p0 + 0x10));
    } else {
        *(u32 *)((u8 *)p0 + 0xc) = p1;
    }
    return 0;
}

#pragma thumb reset

/* w57: bump allocator over a UnkRes_w16 region (iSAudioHeap_Alloc and inlined copies). */

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

static inline BOOL ResIsCur_w57(iSAudioHeap *r) {
    if (r == NULL) {
        return FALSE;
    }
    if (gAudioHeapMan.activeDataHeap == r) {
        return TRUE;
    }
    if (gAudioHeapMan.activeSramHeap == r) {
        return TRUE;
    }
    return FALSE;
}

static inline s32 ResAlloc_w57(iSAudioHeap *r, u32 size, u32 align) {
    u32 rem;
    u32 end;
    if (r->isLocked == 1) {
        Debug_Printf(data_02109104, r->name);
        return 0;
    }
    rem = (u32)r->current % align;
    if (rem != 0) {
        r->current += align - rem;
    }
    end = (u32)(r->current + size);
    if (end >= (u32)(r->base + r->size)) {
        Debug_Printf(data_02109144, size, r->name);
        Debug_Printf(data_0210916c, r->name, r->id);
        Debug_Printf(data_02109184, r->size, r->current - r->base, r->size - (r->current - r->base), r->base, r->base + r->size);
        if (r->isLocked) {
            Debug_Printf(data_021091c8);
        }
        if (ResIsCur_w57(r)) {
            Debug_Printf(data_021091d8);
        }
        Debug_Printf(data_021091e8);
        return 0;
    }
    {
        s32 old = (s32)r->current;
        r->current = (u8 *)end;
        return old;
    }
}

#pragma thumb on
s32 iSAudioHeap_Alloc(iSAudioHeap *r, u32 size, u32 align) {
    return ResAlloc_w57(r, size, align);
}

s32 iSAudioHeap_Clear(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x34) == 1) {
        Debug_Printf(data_021090cc, ((u8 *)p0 + 0x10));
        return 1;
    }
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)((u8 *)p0 + 0x4);
    return 0;
}

s32 iSAudioHeap_Lock(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x34) == 0) {
        *(u8 *)((u8 *)p0 + 0x34) = 1;
        return 0;
    }
    return 1;
}

s32 iSAudioHeap_Unlock(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x34) == 1) {
        *(u8 *)((u8 *)p0 + 0x34) = 0;
        return 0;
    }
    return 1;
}

s32 iSAudioHeap_GetRemaining(u8 *p0) {
    return (*(u32 *)((u8 *)p0 + 0x8) - (*(u32 *)((u8 *)p0 + 0xc) - *(u32 *)((u8 *)p0 + 0x4)));
}

s32 iSAudioHeap_GetSize(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x8);
}

s32 iSAudioHeap_GetBase(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

s32 iSAudioHeap_GiveRemainingTo(u8 *p0, u8 *p1) {
    if ((s32)p1 == (s32)p0) {
        return 1;
    }
    if ((s32)p1 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p1 + 0x8) != 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p1 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) - (*(u32 *)((u8 *)p0 + 0xc) - *(u32 *)((u8 *)p0 + 0x4)));
    s32 t2 = *(u8 *)((u8 *)p1 + 0x34);
    *(u32 *)((u8 *)p1 + 0x4) = t0;
    if (t2 == 1) {
        Debug_Printf(data_021090cc, ((u8 *)p1 + 0x10), t0, t1);
    } else {
        *(u32 *)((u8 *)p1 + 0xc) = t0;
    }
    return 0;
}

s32 iSAudioHeapMan_Init(s32 p0) {
    s32 t0 = ((s32 (*)())Audio_Alloc)(4, p0, 0);
    *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x10) = t0;
    if (t0 == 0) {
        return 1;
    }
    *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0xc) = p0;
    *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x8) = 0;
    return 0;
}

s32 iSAudioHeapMan_AddHeap(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x8);
    if (t0 == *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0xc)) {
        return 1;
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x10) + (t0 << 2)) = p0;
    *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x8) = (*(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x8) + 0x1);
    return 0;
}

#pragma thumb reset

/* w57: bump allocator over a UnkRes_w16 region (iSAudioHeap_Alloc and inlined copies). */

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on
s32 iSAudioHeapMan_AllocData(u32 size, u32 align) {
    iSAudioHeap *r = gAudioHeapMan.activeDataHeap;
    if (r != NULL) {
        return ResAlloc_w57(r, size, align);
    }
    return 0;
}
#pragma thumb reset

/* w57: bump allocator over a UnkRes_w16 region (iSAudioHeap_Alloc and inlined copies). */

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on
s32 iSAudioHeapMan_AllocSram(u32 size, u32 align) {
    iSAudioHeap *r = gAudioHeapMan.activeSramHeap;
    if (r != NULL) {
        Debug_Printf(data_021091ec, size, r->size - (r->current - r->base));
        return ResAlloc_w57(gAudioHeapMan.activeSramHeap, size, align);
    }
    return 0;
}
#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

BOOL iSAudioHeapMan_ClearHeap(s32 hash) {
    u32 i;
    iSAudioHeapManStatics *m = &gAudioHeapMan;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        iSAudioHeap *r = m->heaps[i];
        if (hash == r->id) {
            if (r->isLocked == 1) {
                Debug_Printf(data_021090cc, r->name);
                return TRUE;
            }
            r->current = r->base;
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

static inline BOOL Busy_0205653c(iSAudioHeap *r) {
    if (r->isLocked == 0) {
        r->isLocked = 1;
        return FALSE;
    }
    return TRUE;
}

BOOL iSAudioHeapMan_LockActiveHeaps(void) {
    BOOL a = Busy_0205653c(gAudioHeapMan.activeDataHeap);
    BOOL b = Busy_0205653c(gAudioHeapMan.activeSramHeap);
    if (a || b) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

static inline BOOL Busy_02056584(iSAudioHeap *r) {
    if (r->isLocked == 1) {
        r->isLocked = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL iSAudioHeapMan_UnlockActiveHeaps(void) {
    BOOL a = Busy_02056584(gAudioHeapMan.activeDataHeap);
    BOOL b = Busy_02056584(gAudioHeapMan.activeSramHeap);
    if (a || b) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

s32 iSAudioHeapMan_GetRemaining(s32 hash) {
    u32 i;
    iSAudioHeapManStatics *m = &gAudioHeapMan;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        iSAudioHeap *r = m->heaps[i];
        if (hash == r->id) {
            return r->size - (r->current - r->base);
        }
    }
    return 0;
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

static inline BOOL IsActive_02056600(iSAudioHeap *r) {
    if (r == NULL) {
        return FALSE;
    }
    if (gAudioHeapMan.activeDataHeap == r) {
        return TRUE;
    }
    if (gAudioHeapMan.activeSramHeap == r) {
        return TRUE;
    }
    return FALSE;
}

s32 iSAudioHeapMan_PrintReport(void) {
    u32 i;
    Debug_Printf(data_0210921c);
    for (i = 0; i < gAudioHeapMan.count; i++) {
        iSAudioHeap *r = gAudioHeapMan.heaps[i];
        Debug_Printf(data_0210916c, r->name, r->id);
        Debug_Printf(data_02109184, r->size, r->current - r->base, r->size - (r->current - r->base), r->base, r->base + r->size);
        if (r->isLocked) {
            Debug_Printf(data_021091c8);
        }
        if (IsActive_02056600(r)) {
            Debug_Printf(data_021091d8);
        }
        Debug_Printf(data_021091e8);
    }
    Debug_Printf(data_021091e8);
    return 0;
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

BOOL iSAudioHeapMan_SetActiveDataHeapById(s32 hash) {
    u32 i;
    iSAudioHeapManStatics *m = &gAudioHeapMan;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        iSAudioHeap *r = m->heaps[i];
        if (hash == r->id) {
            gAudioHeapMan.activeDataHeap = r;
            return FALSE;
        }
    }
    gAudioHeapMan.activeDataHeap = NULL;
    return TRUE;
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

#pragma thumb on

BOOL iSAudioHeapMan_SetActiveSramHeapById(s32 hash) {
    u32 i;
    iSAudioHeapManStatics *m = &gAudioHeapMan;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        iSAudioHeap *r = m->heaps[i];
        if (hash == r->id) {
            gAudioHeapMan.activeSramHeap = r;
            return FALSE;
        }
    }
    gAudioHeapMan.activeSramHeap = NULL;
    return TRUE;
}

s32 iSAudioHeapMan_SetActiveDataHeap(s32 p0) {
    if ((s32)p0 == 0) {
        return 1;
    }
    *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x14) = p0;
    return 0;
}

s32 iSAudioHeapMan_SetActiveSramHeap(s32 p0) {
    if ((s32)p0 == 0) {
        return 1;
    }
    *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x4) = p0;
    return 0;
}

s32 iSAudioHeapMan_GetActiveDataHeapId(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x14);
    if (t0 == 0) {
        return 0;
    }
    return *(u32 *)((u8 *)t0 + 0x30);
}

s32 iSAudioHeapMan_GetActiveSramHeapId(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&gAudioHeapMan) + 0x4);
    if (t0 == 0) {
        return 0;
    }
    return *(u32 *)((u8 *)t0 + 0x30);
}

#pragma thumb reset

