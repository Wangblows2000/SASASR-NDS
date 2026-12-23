// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptHeap.h"
#include "engine/Memory/BlockHeap.h"
#include "engine/Memory/Heap.h"
#include "libs/NitroSDK/os/os_mutex.h"

typedef struct UnkObj_0205e880 UnkObj_0205e880;
typedef struct UnkSglHolder_w15 UnkSglHolder_w15;
typedef struct UnkSglSub_w15 UnkSglSub_w15;
typedef struct UnkSglVt_w15 UnkSglVt_w15;
typedef struct UnkSgl_w15 UnkSgl_w15;

/* singleton object created by ScriptHeap_Create (0x3c bytes) */
struct UnkSglVt_w15 {
    void (*f0)(void *self, s32 a);
    u8 pad[0x4c - 4];
    void (*f4c)(void *self);
};

struct UnkSglSub_w15 {
    void *vt;
    u32 f4;
    void *f8;
    void *fc;
};

struct UnkSgl_w15 {
    UnkSglVt_w15 *vt;
    u8 b4;
    UnkSglSub_w15 sub;   /* 0x08 */
    u8 pad18[0xc];
    u8 f24[0x18];        /* 0x24 */
};

struct UnkSglHolder_w15 {
    u32 f0;
    UnkSgl_w15 *inst;
};

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma thumb on

void ScriptHeap_Init(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 1;
    Heap_Push(2);
    s32 t0 = (s32)_Znam(0x3800);
    *(u32 *)((u8 *)((u8 *)&sScriptHeap) + 0x8) = t0;
    *(u32 *)((u8 *)&sScriptHeap) = t0;
    BlockHeap_Init((BlockHeap *)((u8 *)p0 + 0x8), t0, 0x3800);
    Heap_Pop();
}

#pragma thumb reset

extern "C" {

void *_ZnwmPv(u32 size, void *heap);

static inline void SglSubInit_w15(UnkSglSub_w15 *s) {
    s->f8 = data_02108960;
    s->fc = data_0210888c;
}

static inline UnkSgl_w15 *SglCreate_w15(void) {
    UnkSgl_w15 *p = (UnkSgl_w15 *)_ZnwmPv(0x3c, sScriptHeapStorage);
    if (p) {
        p->vt = (UnkSglVt_w15 *)LockedHeap_vtable;
        p->b4 = 0;
        *(void *volatile *)&p->sub.vt = Allocator_vtable;
        SglSubInit_w15(&p->sub);
        p->sub.vt = BlockHeap_vtable;
        OS_InitMutex((OSMutex *)p->f24);
        p->vt = (UnkSglVt_w15 *)ScriptHeap_vtable;
    }
    (*(UnkSglHolder_w15 *)&sScriptHeap).inst = p;
    p->vt->f4c(p);
    return p;
}

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */
struct UnkSglCpp_w15 {
    virtual s32 v00(s32 a);
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual s32 v04(s32 a);
    virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13();  /* 0x4c: init */
    u8 b4;
    UnkSglSub_w15 sub;   /* 0x08 */
    u8 pad18[0xc];
    u8 f24[0x18];        /* 0x24 */
};

#pragma thumb on
#pragma opt_propagation off

extern "C" void ScriptHeap_Create(void) {
    UnkSgl_w15 *p = (UnkSgl_w15 *)_ZnwmPv(0x3c, sScriptHeapStorage);
    if (p) {
        UnkSglSub_w15 *s;
        void *a;
        p->vt = (UnkSglVt_w15 *)LockedHeap_vtable;
        p->b4 = 0;
        a = data_02108960;
        p->sub.vt = Allocator_vtable;
        s = &p->sub;
        s->f8 = a;
        s->fc = data_0210888c;
        p->sub.vt = BlockHeap_vtable;
        OS_InitMutex((OSMutex *)p->f24);
        p->vt = (UnkSglVt_w15 *)ScriptHeap_vtable;
    }
    (*(UnkSglHolder_w15 *)&sScriptHeap).inst = p;
    ((UnkSglCpp_w15 *)p)->v13();
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void BlockHeap_dtor(void) {
}

void ScriptHeap_FreeBuffer(void) {
    _ZdaPv((void *)*(u32 *)((u8 *)((u8 *)&sScriptHeap) + 0x8));
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on
#pragma opt_propagation off

extern "C" s32 ScriptHeap_Alloc(s32 a) {
    if ((*(UnkSglHolder_w15 *)&sScriptHeap).inst == NULL) {
        UnkSgl_w15 *p = (UnkSgl_w15 *)_ZnwmPv(0x3c, sScriptHeapStorage);
        if (p) {
            UnkSglSub_w15 *s;
            void *v;
            p->vt = (UnkSglVt_w15 *)LockedHeap_vtable;
            p->b4 = 0;
            v = data_02108960;
            p->sub.vt = Allocator_vtable;
            s = &p->sub;
            s->f8 = v;
            s->fc = data_0210888c;
            p->sub.vt = BlockHeap_vtable;
            OS_InitMutex((OSMutex *)p->f24);
            p->vt = (UnkSglVt_w15 *)ScriptHeap_vtable;
        }
        (*(UnkSglHolder_w15 *)&sScriptHeap).inst = p;
        ((UnkSglCpp_w15 *)p)->v13();
    }
    return ((UnkSglCpp_w15 *)(*(UnkSglHolder_w15 *)&sScriptHeap).inst)->v00(a);
}

#pragma thumb reset
#pragma opt_propagation reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on
#pragma opt_propagation off

extern "C" void ScriptHeap_Free(s32 a) {
    if ((*(UnkSglHolder_w15 *)&sScriptHeap).inst == NULL) {
        UnkSgl_w15 *p = (UnkSgl_w15 *)_ZnwmPv(0x3c, sScriptHeapStorage);
        if (p) {
            UnkSglSub_w15 *s;
            void *v;
            p->vt = (UnkSglVt_w15 *)LockedHeap_vtable;
            p->b4 = 0;
            v = data_02108960;
            p->sub.vt = Allocator_vtable;
            s = &p->sub;
            s->f8 = v;
            s->fc = data_0210888c;
            p->sub.vt = BlockHeap_vtable;
            OS_InitMutex((OSMutex *)p->f24);
            p->vt = (UnkSglVt_w15 *)ScriptHeap_vtable;
        }
        (*(UnkSglHolder_w15 *)&sScriptHeap).inst = p;
        ((UnkSglCpp_w15 *)p)->v13();
    }
    ((UnkSglCpp_w15 *)(*(UnkSglHolder_w15 *)&sScriptHeap).inst)->v04(a);
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void LockedHeap_unk_02053c80(void) {
}

s32 Allocator_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void Allocator_dtor(void) {
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_Alloc(UnkSglCpp_w15 *p, s32 a) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = (s32)BlockHeap_Alloc((BlockHeap *)&p->sub, a);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_Realloc(UnkSglCpp_w15 *p, s32 a, s32 b) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = ((s32 (*)(UnkSglSub_w15 *, s32, s32))BlockHeap_Realloc)(&p->sub, a, b);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_unk_02053d00(UnkSglCpp_w15 *p, s32 a, s32 b) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = ((s32 (*)(UnkSglSub_w15 *, s32, s32))BlockHeap_unk_0205e660)(&p->sub, a, b);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_unk_02053d38(UnkSglCpp_w15 *p, s32 a, s32 b) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = ((s32 (*)(UnkSglSub_w15 *, s32, s32))BlockHeap_unk_0205e678)(&p->sub, a, b);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

void LockedHeap_Free(s32 p0, s32 p1) {
    OS_LockMutex((OSMutex *)((u8 *)p0 + 0x24));
    BlockHeap_Free((BlockHeap *)((u8 *)p0 + 0x8), (void *)p1);
    OS_UnlockMutex((s32)((u8 *)p0 + 0x24));
}

s32 LockedHeap_AllocForward(u8 *p0, s32 p1) {
    return ((s32 (*)(...))*(u32 *)*(u32 *)p0)(p0, p1, *(u32 *)*(u32 *)p0);
}

s32 LockedHeap_unk_02053d9c(u8 *p0, s32 p1, s32 p2) {
    return ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x8))(p0, p1, p2, *(u32 *)((u8 *)*(u32 *)p0 + 0x8));
}

s32 LockedHeap_unk_02053da8(u8 *p0, s32 p1, s32 p2) {
    return ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0xc))(p0, p1, p2, *(u32 *)((u8 *)*(u32 *)p0 + 0xc));
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_unk_02053db4(UnkSglCpp_w15 *p, s32 a) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = ((s32 (*)(UnkSglSub_w15 *, s32))BlockHeap_unk_0205e668)(&p->sub, a);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_unk_02053de8(UnkSglCpp_w15 *p, s32 a, s32 b) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = ((s32 (*)(UnkSglSub_w15 *, s32, s32))BlockHeap_unk_0205e670)(&p->sub, a, b);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_unk_02053e20(UnkSglCpp_w15 *p, s32 a, s32 b) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = ((s32 (*)(UnkSglSub_w15 *, s32, s32))BlockHeap_unk_0205e680)(&p->sub, a, b);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

s32 LockedHeap_Contains(s32 p0, s32 p1) {
    OS_LockMutex((OSMutex *)((u8 *)p0 + 0x24));
    s32 t0 = BlockHeap_Contains(((u8 *)p0 + 0x8), p1);
    OS_UnlockMutex((s32)((u8 *)p0 + 0x24));
    return t0;
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */
struct UnkSglSubCpp_w15 {
    virtual void v0(s32 a);
    virtual s32 v1(s32 a);
};

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

s32 LockedHeap_Walk(UnkSglCpp_w15 *p, s32 a) {
    s32 r;
    OS_LockMutex((OSMutex *)p->f24);
    r = ((UnkSglSubCpp_w15 *)&p->sub)->v1(a);
    OS_UnlockMutex((s32)p->f24);
    return r;
}
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

void LockedHeap_GetStats(UnkSglCpp_w15 *p, s32 a) {
    OS_LockMutex((OSMutex *)p->f24);
    ((UnkSglSubCpp_w15 *)&p->sub)->v0(a);
    OS_UnlockMutex((s32)p->f24);
}
}

#pragma thumb reset

/* singleton object created by ScriptHeap_Create (0x3c bytes) */

#pragma thumb on

BOOL LockedHeap_GetBlockSize(LockedHeap *p, s32 a, s32 b) {
    void *m = ((u8 *)&p->mutex);
    OS_LockMutex((OSMutex *)m);
    if (BlockHeap_GetBlockSize(&p->heap, (u8 *)a, (s32 *)b)) {
        OS_UnlockMutex((s32)m);
        return TRUE;
    }
    OS_UnlockMutex((s32)m);
    return FALSE;
}

#pragma thumb reset

extern "C" {

}

/* C++ view of the sub-object at +8 */

/* C++ view of UnkSgl_w15 for virtual calls (vptr at 0) */

#pragma thumb on

extern "C" {

void LockedHeap_DumpStats(UnkSglCpp_w15 *p) {
    OS_LockMutex((OSMutex *)p->f24);
    if (!p->b4) {
        p->v13();
    }
    BlockHeap_Dump((UnkObj_0205e880 *)&p->sub);
}
}

void ScriptHeap_dtor(void) {
}

s32 ScriptHeap_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 LockedHeap_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void LockedHeap_dtor(void) {
}

#pragma thumb reset

