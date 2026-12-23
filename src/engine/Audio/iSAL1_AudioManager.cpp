// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/STAudio.h"
#include "engine/Audio/iSAL1_Channel.h"
#include "engine/Audio/iSAL1_Group.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/iSAL1_Streamer.h"
#include "engine/Audio/iSAudioHeap.h"
#include "engine/Audio/types.h"
#include "game/Racer/Racer.h"

typedef struct UnkCfg_020576f4 UnkCfg_020576f4;
typedef struct UnkStruct_02109308 UnkStruct_02109308;

struct UnkCfg_020576f4 {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[0x1c];
    s32 f2c;
};

struct UnkStruct_02109308 {
    u8 pad0[0xc];
    void *fc;
    u8 pad10[0x1c];
    void *f2c;
};

#pragma thumb on
void iSAL1_AudioManager_InitLists(iSAL1_AudioManager *o)
{
    u32 *p;
    s32 i;
    o->unk_94 = 0;
    o->base.typeId = ((u32 (*)(const char *))Audio_HashString)(data_02109544);
    o->dataGlobalHeap = 0;
    o->dataGameHeap = 0;
    o->sramGlobalHeap = 0;
    o->sramGameHeap = 0;
    p = ((u32 * (*)(u32, u32, u32))Audio_Alloc)(4, 0xc8, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->lists[3].items = (void **)p;
    for (i = 0; i < 0xc8; i++) {
        o->lists[3].items[i] = 0;
    }
    o->lists[3].capacity = 0xc8;
    p = ((u32 * (*)(u32, u32, u32))Audio_Alloc)(4, 0x18, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->lists[0].items = (void **)p;
    for (i = 0; i < 0x18; i++) {
        o->lists[0].items[i] = 0;
    }
    o->lists[0].capacity = 0x18;
    p = ((u32 * (*)(u32, u32, u32))Audio_Alloc)(4, 8, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->lists[4].items = (void **)p;
    for (i = 0; i < 8; i++) {
        o->lists[4].items[i] = 0;
    }
    o->lists[4].capacity = 8;
    p = ((u32 * (*)(u32, u32, u32))Audio_Alloc)(4, 0xc, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->lists[1].items = (void **)p;
    for (i = 0; i < 0xc; i++) {
        o->lists[1].items[i] = 0;
    }
    o->lists[1].capacity = 0xc;
    p = ((u32 * (*)(u32, u32, u32))Audio_Alloc)(4, 8, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->lists[2].items = (void **)p;
    for (i = 0; i < 8; i++) {
        o->lists[2].items[i] = 0;
    }
    o->lists[2].capacity = 8;
    o->subHeapCount = 0;
    o->dataSubHeaps = 0;
    o->sramSubHeaps = 0;
    o->heapState = 0;
    o->musicVolume = 100;
}

BOOL iSAL1_AudioManager_CreateHeaps(iSAL1_AudioManager *o, u32 a, u32 b, u32 c, u32 d, s8 n)
{
    char buf[0x20];
    void *p;
    u8 i;
    s32 cnt;

    if (o->dataGlobalHeap != NULL) {
        return TRUE;
    }
    if (o->heapState != 0) {
        return TRUE;
    }
    p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x38, 1, 0);
    if (p != NULL) {
        p = (void *)iSAudioHeap_ctorWithMemory((u8 *)p, a, b, (s32)((void * *)&sAudioHeapNames)[2]);
    }
    o->dataGlobalHeap = p;
    p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x38, 1, 0);
    if (p != NULL) {
        p = (void *)iSAudioHeap_ctorWithMemory((u8 *)p, c, d, (s32)((void * *)&sAudioHeapNames)[12]);
    }
    o->sramGlobalHeap = p;
    p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x38, 1, 0);
    if (p != NULL) {
        p = iSAudioHeap_ctor((iSAudioHeap *)p, (const char *)((void * *)&sAudioHeapNames)[1]);
    }
    o->dataGameHeap = p;
    p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x38, 1, 0);
    if (p != NULL) {
        p = iSAudioHeap_ctor((iSAudioHeap *)p, (const char *)((void * *)&sAudioHeapNames)[6]);
    }
    o->sramGameHeap = p;
    cnt = n;
    o->subHeapCount = cnt;
    ((void (*)(s32, const char *))iSAudioHeapMan_Init)(cnt * 2 + 4, data_02109558);
    iSAudioHeapMan_AddHeap((s32)o->dataGlobalHeap);
    iSAudioHeapMan_AddHeap((s32)o->sramGlobalHeap);
    iSAudioHeapMan_AddHeap((s32)o->dataGameHeap);
    iSAudioHeapMan_AddHeap((s32)o->sramGameHeap);
    i = 0;
    if ((o->sramSubHeaps = (void **)((void * (*)(u32, u32, u32))Audio_Alloc)(4, cnt, 0)) == NULL) {
        return TRUE;
    }
    o->dataSubHeaps = (void **)((void * (*)(u32, u32, u32))Audio_Alloc)(4, cnt, i);
    if (o->sramSubHeaps == NULL) {
        return TRUE;
    }
    for (; i < cnt; i++) {
        AudioUtil_SPrintf(buf, data_02109568, ((void * *)&sAudioHeapNames)[0], i);
        p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x38, 1, 0);
        if (p != NULL) {
            p = iSAudioHeap_ctor((iSAudioHeap *)p, buf);
        }
        if (p != NULL) {
            o->dataSubHeaps[i] = p;
            iSAudioHeapMan_AddHeap((s32)p);
        }
        AudioUtil_SPrintf(buf, data_02109568, ((void * *)&sAudioHeapNames)[9], i);
        p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x38, 1, 0);
        if (p != NULL) {
            p = iSAudioHeap_ctor((iSAudioHeap *)p, buf);
        }
        if (p != NULL) {
            o->sramSubHeaps[i] = p;
            iSAudioHeapMan_AddHeap((s32)p);
        }
    }
    iSAudioHeapMan_SetActiveDataHeapById((s32)((void * *)&sAudioHeapNames)[5]);
    iSAudioHeapMan_SetActiveSramHeapById((s32)((void * *)&sAudioHeapNames)[13]);
    (*(u8 *)&gAudioHeapMan) = 1;
    o->heapState = 1;
    return FALSE;
}

s32 iSAL1_AudioManager_StartGameHeaps(iSAL1_AudioManager *o) {
    UnkStruct_02109308 *g;
    if (o->dataGlobalHeap == NULL) {
        return 1;
    }
    if (o->heapState != 1) {
        return 1;
    }
    iSAudioHeap_Lock((s32)o->dataGlobalHeap);
    iSAudioHeap_GiveRemainingTo((u8 *)o->dataGlobalHeap, (u8 *)o->dataGameHeap);
    iSAudioHeap_Lock((s32)o->sramGlobalHeap);
    iSAudioHeap_GiveRemainingTo((u8 *)o->sramGlobalHeap, (u8 *)o->sramGameHeap);
    g = (UnkStruct_02109308 *)&sAudioHeapNames;
    iSAudioHeapMan_SetActiveDataHeapById((s32)g->fc);
    iSAudioHeapMan_SetActiveSramHeapById((s32)g->f2c);
    o->heapState = 2;
    return 0;
}

s32 iSAL1_AudioManager_LockGameHeaps(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xe0) != 2) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd4);
    if (t0 == 0) {
        return 1;
    }
    if (*(u8 *)(t0 + 0x34) == 0) {
        return 1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t1 == 0) {
        return 1;
    }
    s32 t2 = *(u8 *)(t1 + 0x34);
    if (t2 == 1) {
        return 1;
    }
    ((s32 (*)(...))iSAudioHeap_Lock)(t1, t2);
    ((s32 (*)(...))iSAudioHeap_Lock)(*(u32 *)((u8 *)p0 + 0xd0));
    return 0;
}

s32 iSAL1_AudioManager_UnlockGameHeaps(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xe0) != 2) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0xd4) == 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = *(u8 *)(t0 + 0x34);
    if (t1 == 0) {
        return 1;
    }
    ((s32 (*)(...))iSAudioHeap_Unlock)(t0, t1);
    ((s32 (*)(...))iSAudioHeap_Unlock)(*(u32 *)((u8 *)p0 + 0xd0));
    return 0;
}

void iSAL1_AudioManager_LockActiveHeaps(void) {
    iSAudioHeapMan_LockActiveHeaps();
}

void iSAL1_AudioManager_UnlockActiveHeaps(void) {
    iSAudioHeapMan_UnlockActiveHeaps();
}

struct UnkObj_020576f4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11(void *a, void *b); /* 0x44 */
    u8 pad4[0x7c];
    void **f80;
    void **f84;
    u8 pad88[0x48];
    void *fd0;
    u8 padd4[4];
    void *fd8;
    u8 fdc;
    u8 paddd[3];
    s32 fe0;
};

extern "C" {

s32 iSAL1_AudioManager_ClearGameHeaps(UnkObj_020576f4 *o) {
    u8 i;
    if (o->fe0 != 2) {
        return 1;
    }
    if (o->fd8 == NULL) {
        return 1;
    }
    if (o->fd0 == NULL) {
        return 1;
    }
    for (i = 0; i < o->fdc; i++) {
        o->v11(o->f80[i], o->f84[i]);
        iSAudioHeap_Unlock((s32)o->f84[i]);
        iSAudioHeap_SetMemory((u8 *)o->f84[i], 0, 0);
        iSAudioHeap_Lock((s32)o->f84[i]);
        iSAudioHeap_Unlock((s32)o->f80[i]);
        iSAudioHeap_SetMemory((u8 *)o->f80[i], 0, 0);
        iSAudioHeap_Lock((s32)o->f80[i]);
    }
    iSAudioHeap_Unlock((s32)o->fd8);
    iSAudioHeap_Unlock((s32)o->fd0);
    o->v11(o->fd8, o->fd0);
    iSAudioHeapMan_ClearHeap((*(UnkCfg_020576f4 *)&sAudioHeapNames).fc);
    iSAudioHeapMan_ClearHeap((*(UnkCfg_020576f4 *)&sAudioHeapNames).f2c);
    iSAudioHeap_Lock((s32)o->fd8);
    iSAudioHeap_Lock((s32)o->fd0);
    return 0;
}
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

struct UnkObj_w17 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k); /* 0xa4: lock set k */
    virtual void v2a(s32 k); /* 0xa8: unlock set k */
    virtual void v2b();      /* 0xac */
    u8 pad4[0x2c];
    iSAL0_List set[5];       /* 0x30 */
};

/* iteration helpers (inlined in the originals) */
static inline BOOL PtrSet_w17_Next(iSAL0_List *s, s32 *pos) {
    s32 i = ++*pos;
    for (; *pos < s->capacity; ++*pos) {
        if (s->items[i]) { s->cursor = i; return TRUE; }
    }
    return FALSE;
}

static inline void *PtrSet_w17_Get(iSAL0_List *s) {
    if (s->cursor < 0) {
        return 0;
    }
    return s->items[s->cursor];
}

#pragma thumb on

struct UnkElem_020577f8 {
    virtual void v0();
};

extern "C" {

s32 iSAL1_AudioManager_DestroyItemsInHeap(UnkObj_w17 *o, void *res, u32 len) {
    u8 *lo;
    u8 *hi;
    if (res == NULL) {
        return 1;
    }
    if (len == 0) {
        return 1;
    }
    if (((u32 (*)(void *))iSAudioHeap_GetSize)(res) == 0) {
        return 1;
    }
    lo = ((u8 * (*)(void *))iSAudioHeap_GetBase)(res);
    hi = lo + (((u32 (*)(void *))iSAudioHeap_GetSize)(res) - 1);
    o->v29(3);
    o->set[3].cursor = -1;
    while (PtrSet_w17_Next(&o->set[3], &o->set[3].cursor)) {
        UnkElem_020577f8 *e = (UnkElem_020577f8 *)PtrSet_w17_Get(&o->set[3]);
        if (e != NULL && (u8 *)e >= lo && (u8 *)e <= hi) {
            s32 j;
            e->v0();
            for (j = o->set[3].cursor; j < o->set[3].capacity - 1; j++) {
                o->set[3].items[j] = o->set[3].items[j + 1];
            }
            o->set[3].items[o->set[3].capacity - 1] = 0;
            if (o->set[3].cursor >= 0) {
                o->set[3].cursor--;
            }
            o->set[3].count--;
        }
    }
    o->v2a(3);
    return 0;
}
}

#pragma thumb reset

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */

/* resource manager at gAudioHeapMan */

static inline void *getA_020578e0(UnkStruct_020578e0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_020578e0(UnkStruct_020578e0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}

#pragma thumb on
s32 iSAL1_AudioManager_CreateSubHeaps(UnkStruct_020578e0 *o, u32 n) {
    u32 a;
    u32 b;
    u32 sa;
    u32 sb;
    void *firstA;
    void *firstB;
    u8 i;

    if (n > o->fdc) {
        return 1;
    }
    if (o->fd4->isLocked == 0) {
        return 1;
    }
    a = iSAudioHeap_GetRemaining((u8 *)o->fd8);
    b = iSAudioHeap_GetRemaining((u8 *)o->fd0);
    if (a == 0 || b == 0) {
        return 1;
    }
    sa = a / n;
    sa &= ~3;
    sb = b / n;
    sb &= ~3;
    if (sa == 0 || sb == 0) {
        return 1;
    }
    firstA = NULL;
    firstB = NULL;
    for (i = 0; i < n; i++) {
        s32 p = iSAudioHeap_Alloc(o->fd8, sa, 4);
        void *e = getA_020578e0(o, i);
        if (e != NULL) {
            ((void (*)(void *, s32, u32))iSAudioHeap_SetMemory)(e, p, sa);
            iSAudioHeap_Lock((s32)e);
            if (i == 0) {
                firstA = e;
            }
        }
        p = iSAudioHeap_Alloc(o->fd0, sb, gAudioSramAlign);
        e = getB_020578e0(o, i);
        if (e != NULL) {
            ((void (*)(void *, s32, u32))iSAudioHeap_SetMemory)(e, p, sb);
            iSAudioHeap_Lock((s32)e);
            if (i == 0) {
                firstB = e;
            }
        }
    }
    iSAudioHeap_Lock((s32)o->fd8);
    iSAudioHeap_Lock((s32)o->fd0);
    if (firstA != NULL) {
        iSAudioHeapMan_SetActiveDataHeap((s32)firstA);
    }
    if (firstB != NULL) {
        iSAudioHeapMan_SetActiveSramHeap((s32)firstB);
    }
    return 0;
}

s32 iSAL1_AudioManager_unk_02057a3c(void) {
    return 0;
}

#pragma thumb reset

static inline void *getA_02057a40(iSAL1_AudioManager *o, u32 i) {
    if (i >= (u8)o->subHeapCount) return NULL;
    if (o->dataSubHeaps == NULL) return NULL;
    return o->dataSubHeaps[i];
}
static inline void *getB_02057a40(iSAL1_AudioManager *o, u32 i) {
    if (i >= (u8)o->subHeapCount) return NULL;
    if (o->sramSubHeaps == NULL) return NULL;
    return o->sramSubHeaps[i];
}
#pragma thumb on
s32 iSAL1_AudioManager_SetActiveSubHeap(iSAL1_AudioManager *o, u32 i) {
    void *p = getA_02057a40(o, i);
    if (p != NULL) {
        iSAudioHeapMan_SetActiveDataHeap((s32)p);
    } else {
        return 1;
    }
    p = getB_02057a40(o, i);
    if (p != NULL) {
        iSAudioHeapMan_SetActiveSramHeap((s32)p);
    } else {
        return 1;
    }
    return 0;
}

struct UnkObj_02057aa0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11(void *a, void *b); /* 0x44 */
    u8 pad4[0x7c];
    void **f80;
    void **f84;
    u8 pad88[0x54];
    u8 fdc;
};

static inline void *getA_02057aa0(UnkObj_02057aa0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_02057aa0(UnkObj_02057aa0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}

extern "C" {

s32 iSAL1_AudioManager_ClearSubHeap(UnkObj_02057aa0 *o, u32 i) {
    void *a = getA_02057aa0(o, i);
    void *b;
    if (a == NULL) {
        return 1;
    }
    b = getB_02057aa0(o, i);
    if (b == NULL) {
        return 1;
    }
    ((void (*)(void *))iSAudioHeap_Unlock)(a);
    ((void (*)(void *))iSAudioHeap_Unlock)(b);
    o->v11(a, b);
    ((void (*)(void *))iSAudioHeap_Clear)(a);
    ((void (*)(void *))iSAudioHeap_Clear)(b);
    ((void (*)(void *))iSAudioHeap_Lock)(a);
    ((void (*)(void *))iSAudioHeap_Lock)(b);
    return 0;
}
}

#pragma thumb reset

static inline void *getA_func_02057b1c(iSAL1_AudioManager *o, u32 i) {
    if (i >= (u8)o->subHeapCount) return NULL;
    if (o->dataSubHeaps == NULL) return NULL;
    return o->dataSubHeaps[i];
}
static inline void *getB_func_02057b1c(iSAL1_AudioManager *o, u32 i) {
    if (i >= (u8)o->subHeapCount) return NULL;
    if (o->sramSubHeaps == NULL) return NULL;
    return o->sramSubHeaps[i];
}

#pragma thumb on
s32 iSAL1_AudioManager_UnlockSubHeap(iSAL1_AudioManager *o, u32 i) {
    void *a = getA_func_02057b1c(o, i);
    void *b;
    if (a == NULL) {
        return 1;
    }
    b = getB_func_02057b1c(o, i);
    if (b == NULL) {
        return 1;
    }
    iSAudioHeap_Unlock((s32)a);
    iSAudioHeap_Unlock((s32)b);
    return 0;
}
#pragma thumb reset

static inline void *getA_func_02057b74(iSAL1_AudioManager *o, u32 i) {
    if (i >= (u8)o->subHeapCount) return NULL;
    if (o->dataSubHeaps == NULL) return NULL;
    return o->dataSubHeaps[i];
}
static inline void *getB_func_02057b74(iSAL1_AudioManager *o, u32 i) {
    if (i >= (u8)o->subHeapCount) return NULL;
    if (o->sramSubHeaps == NULL) return NULL;
    return o->sramSubHeaps[i];
}

#pragma thumb on
s32 iSAL1_AudioManager_LockSubHeap(iSAL1_AudioManager *o, u32 i) {
    void *a = getA_func_02057b74(o, i);
    void *b;
    if (a == NULL) {
        return 1;
    }
    b = getB_func_02057b74(o, i);
    if (b == NULL) {
        return 1;
    }
    iSAudioHeap_Lock((s32)a);
    iSAudioHeap_Lock((s32)b);
    return 0;
}

struct UnkObj_02057bcc {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual void v09(); /* 0x24 */
    virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e();
    virtual void v1f(); /* 0x7c */
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); /* 0xa0 */
};

extern "C" {
s32 iSAL1_AudioManager_Init(UnkObj_02057bcc *o) {
    o->v28();
    o->v1f();
    o->v09();
    return 0;
}
}

void iSAL1_AudioManager_Reset(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x8c) = 0x1000;
    *(u16 *)((u8 *)p0 + 0x90) = 0;
    *(u8 *)((u8 *)p0 + 0x92) = 0;
    *(u8 *)((u8 *)p0 + 0xc8) = 1;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x94);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    }
    *(u16 *)((u8 *)p0 + 0x88) = 0;
}

void func_02057c28(void) {
}

s32 iSAL1_AudioManager_DebugPrintVoices(void) {
    return 0;
}

s32 iSAL1_AudioManager_unk_02057c30(void) {
    return 0;
}

#pragma thumb reset

static inline BOOL next_02057c34(iSAL1_AudioManager *o, s32 *pos) {
    s32 i = ++*pos;
    for (; *pos < o->lists[0].capacity; ++*pos) {
        if (o->lists[0].items[i]) { o->lists[0].cursor = i; return TRUE; }
    }
    return FALSE;
}
static inline void *get_02057c34(iSAL1_AudioManager *o) {
    if (o->lists[0].cursor < 0) {
        return NULL;
    }
    return o->lists[0].items[o->lists[0].cursor];
}

static inline void add_02057c34(iSAL1_AudioManager *o, void *item) {
    s32 i;
    if (o->lists[0].count >= o->lists[0].capacity / 4 * 3) {
        Debug_Printf((const char *)data_0210943c, o->lists[0].count + 1, o->lists[0].capacity);
    }
    for (i = 0; i < o->lists[0].capacity; i++) {
        if (o->lists[0].items[i] == NULL) { o->lists[0].items[i] = item; o->lists[0].count++; return; }
    }
}
#pragma thumb on
s32 iSAL1_AudioManager_AddChannel(iSAL1_AudioManager *o, void *item) {
    if (item == NULL) {
        return 1;
    }
    o->lists[0].cursor = -1;
    while (next_02057c34(o, &o->lists[0].cursor)) {
        if (iSAL1_Item_GetId((u8 *)get_02057c34(o)) == iSAL1_Item_GetId((u8 *)item)) {
            return 1;
        }
    }
    add_02057c34(o, item);
    return 0;
}

struct UnkItem_02057ce4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18();
    virtual void v19(); /* 0x64 */
};

static inline UnkItem_02057ce4 *get_02057ce4(iSAL1_AudioManager *o, s32 i) {
    if (i < 0) return 0;
    if (i >= o->lists[0].capacity) return 0;
    return (UnkItem_02057ce4 *)o->lists[0].items[i];
}

extern "C" s32 iSAL1_AudioManager_AcquireChannel(iSAL1_AudioManager *o, UnkItem_02057ce4 **out) {
    s16 n = (s16)o->lists[0].count;
    UnkItem_02057ce4 *found = 0;
    s16 j;
    for (j = 0; j < n; j++) {
        s16 idx = (s16)((j + o->nextChannel) % n);
        UnkItem_02057ce4 *e = get_02057ce4(o, idx);
        if (e != 0 && !iSAL1_Channel_GetState((u8 *)e)) {
            found = e;
            o->nextChannel = (idx + 1) % n;
            break;
        }
    }
    if (found != 0) {
        found->v19();
        *out = found;
        return 0;
    }
    *out = 0;
    return 0xf;
}

struct UnkItem_02057d74 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19();
    virtual s32 v1a(); /* 0x68 */
};

struct UnkObj_02057d74 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k); /* 0xa4 */
    virtual void v2a(s32 k); /* 0xa8 */
    u8 pad4[0x2c];
    UnkItem_02057d74 **arr;
    s32 count;
    s32 cap;
    s32 cur;
};

static inline BOOL next_02057d74(UnkObj_02057d74 *o, s32 *pos) {
    s32 i = ++*pos;
    for (; *pos < o->cap; ++*pos) {
        if (o->arr[i]) { o->cur = i; return TRUE; }
    }
    return FALSE;
}

static inline UnkItem_02057d74 *get_02057d74(UnkObj_02057d74 *o) {
    if (o->cur < 0) {
        return 0;
    }
    return o->arr[o->cur];
}

extern "C" s32 iSAL1_AudioManager_ReleaseChannel(UnkObj_02057d74 *o, UnkItem_02057d74 *item) {
    u8 found = FALSE;
    UnkItem_02057d74 *e = 0;
    o->v29(0);
    o->cur = -1;
    while (next_02057d74(o, &o->cur)) {
        e = get_02057d74(o);
        if (e == item) {
            found = TRUE;
            break;
        }
    }
    o->v2a(0);
    if (found == TRUE) {
        return e->v1a();
    }
    return 10;
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

struct Set_02057e00 {
    void **arr; s32 count; s32 cap; s32 cur;
    void Add(void *item);
};

struct UnkObj_02057e00 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k); /* 0xa4 */
    virtual void v2a(s32 k); /* 0xa8 */
    u8 pad4[0x2c];
    Set_02057e00 set[5];  /* 0x30 */
};

inline void Set_02057e00::Add(void *item) {
    s32 i;
    if (count >= cap / 4 * 3) {
        ((void (*)(const void *, ...))Debug_Printf)(data_021093d4, count + 1, cap);
    }
    for (i = 0; i < cap; i++) {
        if (arr[i] == NULL) { arr[i] = item; count++; return; }
    }
}

extern "C" s32 iSAL1_AudioManager_AddMasterGroup(UnkObj_02057e00 *o, void *item) {
    o->v29(2);
    o->set[2].Add(item);
    o->v2a(2);
    return 0;
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

struct Set_02057e64 {
    void **arr; s32 count; s32 cap; s32 cur;
    void Add(void *item);
};

struct UnkObj_02057e64 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k); /* 0xa4 */
    virtual void v2a(s32 k); /* 0xa8 */
    u8 pad4[0x2c];
    Set_02057e64 set[5];  /* 0x30 */
};

inline void Set_02057e64::Add(void *item) {
    s32 i;
    if (count >= cap / 4 * 3) {
        ((void (*)(const void *, ...))Debug_Printf)(data_021093d4, count + 1, cap);
    }
    for (i = 0; i < cap; i++) {
        if (arr[i] == NULL) { arr[i] = item; count++; return; }
    }
}

extern "C" s32 iSAL1_AudioManager_AddSubGroup(UnkObj_02057e64 *o, void *item) {
    o->v29(1);
    o->set[1].Add(item);
    o->v2a(1);
    return 0;
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

static inline BOOL Find_02057ec8(UnkObj_w17 *o, s32 k, s32 id, void **out) {
    u8 found = FALSE;
    void *e = 0;
    o->v29(k);
    o->set[k].cursor = -1;
    while (PtrSet_w17_Next(&o->set[k], &o->set[k].cursor)) {
        e = PtrSet_w17_Get(&o->set[k]);
        if (id == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            found = TRUE;
            break;
        }
    }
    o->v2a(k);
    *out = e;
    return found;
}

extern "C" s32 iSAL1_AudioManager_SetSubGroupMasterParent(UnkObj_w17 *o, s32 idA, s32 idB) {
    void *a;
    void *b;
    if (!Find_02057ec8(o, 1, idA, &a)) {
        return 2;
    }
    if (!Find_02057ec8(o, 2, idB, &b)) {
        return 2;
    }
    return ((s32 (*)(void *, void *))iSAL1_Group_SetParent)(a, b);
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

extern "C" {

s32 iSAL1_AudioManager_SetMasterGroupParent(UnkObj_w17 *o, s32 ka, s32 kb) {
    void *a = 0;
    void *b = 0;
    s32 ret;
    o->v29(2);
    o->set[2].cursor = -1;
    while (PtrSet_w17_Next(&o->set[2], &o->set[2].cursor)) {
        void *e = PtrSet_w17_Get(&o->set[2]);
        if (ka == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            a = e;
        } else if (kb == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            b = e;
        }
        if (a != 0 && b != 0) {
            break;
        }
    }
    o->v2a(2);
    ret = 2;
    if (a == 0) {
        return ret;
    }
    if (b != 0) {
        ret = ((s32 (*)(void *, void *))iSAL1_Group_SetParent)(a, b);
    }
    return ret;
}
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

extern "C" {

s32 iSAL1_AudioManager_SetSubGroupParent(UnkObj_w17 *o, s32 ka, s32 kb) {
    void *a = 0;
    void *b = 0;
    o->v29(1);
    o->set[1].cursor = -1;
    while (PtrSet_w17_Next(&o->set[1], &o->set[1].cursor)) {
        void *e = PtrSet_w17_Get(&o->set[1]);
        if (ka == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            a = e;
        } else if (kb == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            b = e;
        }
        if (a != 0 && b != 0) {
            break;
        }
    }
    o->v2a(1);
    if (a == 0) {
        return 2;
    }
    if (b == 0) {
        return 2;
    }
    return ((s32 (*)(void *, void *))iSAL1_Group_SetParent)(a, b);
}
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

extern "C" {

void *iSAL1_AudioManager_FindGroup(UnkObj_w17 *o, s32 id) {
    o->v29(2);
    o->set[2].cursor = -1;
    while (PtrSet_w17_Next(&o->set[2], &o->set[2].cursor)) {
        void *e = PtrSet_w17_Get(&o->set[2]);
        if (e != 0 && id == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            o->v2a(2);
            return e;
        }
    }
    o->v2a(2);
    o->v29(1);
    o->set[1].cursor = -1;
    while (PtrSet_w17_Next(&o->set[1], &o->set[1].cursor)) {
        void *e = PtrSet_w17_Get(&o->set[1]);
        if (e != 0 && id == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            o->v2a(1);
            return e;
        }
    }
    o->v2a(1);
    return 0;
}
}

#pragma thumb reset

// iSAL1_AudioManager_AddSceneItem main 0x02058258: diff 3 bytes, 5 insns, 100/100 bytes, cc dsi/1.1, from src/w17/iSAL1_AudioManager_AddSceneItem.c 2026-12-07T23:36:01
/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

struct Set_02058258 {
    void **arr; s32 count; s32 cap; s32 cur;
    void Add(void *item);
    BOOL AddB(void *item);
    s32 Limit() { return cap / 4 * 3; }
};

struct UnkObj_02058258 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k); /* 0xa4 */
    virtual void v2a(s32 k); /* 0xa8 */
    u8 pad4[0x2c];
    Set_02058258 set[5];  /* 0x30 */
};

inline void Set_02058258::Add(void *item) {
    s32 i;
    if (count >= cap / 4 * 3) {
        ((void (*)(const void *, ...))Debug_Printf)(data_021093a0, count + 1, cap);
    }
    for (i = 0; i < cap; i++) {
        if (arr[i] == NULL) { arr[i] = item; count++; break; }
    }
}
extern "C" s32 iSAL1_AudioManager_AddSceneItem(UnkObj_02058258 *o, void *item) {
    o->v29(3);
    o->set[3].Add(item);
    o->v2a(3);
    return 0;
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

extern "C" {

void *iSAL1_AudioManager_FindSceneItemByName(UnkObj_w17 *o, const char *name) {
    o->v29(3);
    o->set[3].cursor = -1;
    while (PtrSet_w17_Next(&o->set[3], &o->set[3].cursor)) {
        void *e = PtrSet_w17_Get(&o->set[3]);
        if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(((const char * (*)(void *))iSAL1_Item_GetName)(e), name) == 0) {
            o->v2a(3);
            return e;
        }
    }
    o->v2a(3);
    return 0;
}
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

extern "C" {

void *iSAL1_AudioManager_FindSceneItem(UnkObj_w17 *o, s32 id) {
    o->v29(3);
    o->set[3].cursor = -1;
    while (PtrSet_w17_Next(&o->set[3], &o->set[3].cursor)) {
        void *e = PtrSet_w17_Get(&o->set[3]);
        if (e != 0 && ((s32 (*)(void *))iSAL1_Item_GetId)(e) == id) {
            o->v2a(3);
            return e;
        }
    }
    o->v2a(3);
    return 0;
}
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

extern "C" {

static inline void Add_020583d0(iSAL0_List *s, void *e) {
    s32 i;
    if (s->count >= s->capacity / 4 * 3) {
        Debug_Printf(data_02109408, s->count + 1, s->capacity);
    }
    for (i = 0; i < s->capacity; i++) {
        if (s->items[i] == 0) {
            s->items[i] = e;
            s->count++;
            break;
        }
    }
}

s32 iSAL1_AudioManager_AddStreamer(UnkObj_w17 *o, void *e) {
    s32 i;
    if (e == 0) {
        return 1;
    }
    o->v29(4);
    o->set[4].cursor = -1;
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cursor)) {
        void *x = PtrSet_w17_Get(&o->set[4]);
        if (((s32 (*)(void *))iSAL1_Item_GetId)(x) == ((s32 (*)(void *))iSAL1_Item_GetId)(e)) {
            o->v2a(4);
            return 1;
        }
    }
    Add_020583d0(&o->set[4], e);
    o->v2a(4);
    return 0;
}
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

/* C++ only: polymorphic element stored in UnkObj_w17 sets. */
struct UnkItem_w17 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17();  /* 0x5c */
    virtual s32 v18();   /* 0x60 */
    virtual void v19();  /* 0x64 */
    virtual s32 v1a();   /* 0x68 */
};

#pragma thumb on

extern "C" {

s32 iSAL1_AudioManager_AcquireStreamer(UnkObj_w17 *o, UnkItem_w17 **out) {
    u8 found = FALSE;
    UnkItem_w17 *e = 0;
    o->v29(4);
    o->set[4].cursor = -1;
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cursor)) {
        e = (UnkItem_w17 *)PtrSet_w17_Get(&o->set[4]);
        if (!iSAL1_Streamer_GetState((u8 *)e)) {
            found = TRUE;
            break;
        }
    }
    o->v2a(4);
    if (found == TRUE) {
        e->v17();
        *out = e;
        return 0;
    }
    return 0x10;
}
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

/* C++ only: polymorphic element stored in UnkObj_w17 sets. */

#pragma thumb on

extern "C" s32 iSAL1_AudioManager_ReleaseStreamer(UnkObj_w17 *o, UnkItem_w17 *item) {
    u8 found = FALSE;
    UnkItem_w17 *e = 0;
    o->v29(4);
    o->set[4].cursor = -1;
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cursor)) {
        e = (UnkItem_w17 *)PtrSet_w17_Get(&o->set[4]);
        if (e == item) {
            found = TRUE;
            break;
        }
    }
    o->v2a(4);
    if (found == TRUE) {
        return e->v18();
    }
    return 0x15;
}

s32 iSAL1_AudioManager_SetMasterAttenuation(s32 p0, s32 p1) {
    *(u16 *)((u8 *)p0 + 0x90) = p1;
    return 0;
}

s32 iSAL1_AudioManager_GetMasterAttenuation(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x92) == 1) {
        return 0x2710;
    }
    return *(u16 *)((u8 *)p0 + 0x90);
}

void iSAL1_AudioManager_GetMasterFrequency(u8 *p0, s32 p1) {
    *(u32 *)p0 = *(u32 *)((u8 *)p1 + 0x8c);
}

s32 iSAL1_AudioManager_SetMuted(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x92) = p1;
    return 0;
}

s32 iSAL1_AudioManager_IsMuted(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x92);
}

struct UnkObj_02058608 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual BOOL v26(s32 a); /* 0x98 */
    virtual BOOL v27(s32 a); /* 0x9c */
};

extern "C" BOOL iSAL1_AudioManager_Update(UnkObj_02058608 *o, s32 a) {
    BOOL r = FALSE;
    if (o->v26(a)) {
        r = TRUE;
    }
    if (o->v27(a)) {
        r = TRUE;
    }
    return r ? TRUE : FALSE;
}

#pragma thumb reset

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */

/* iteration helpers (inlined in the originals) */

#pragma thumb on

struct UnkElem_0205863c {
    virtual void v00();
    virtual void v01();
    virtual void v02(s32 a);
};

struct UnkObj_0205863c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual BOOL v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 k);
    virtual void v2a(s32 k);
    u8 pad4[0x2c];
    iSAL0_List set[5];
    u8 pad80[0x48];
    u8 fc8;
};

static inline void Update_0205863c(UnkObj_0205863c *o, s32 k, s32 a) {
    o->v29(k);
    o->set[k].cursor = -1;
    while (PtrSet_w17_Next(&o->set[k], &o->set[k].cursor)) {
        UnkElem_0205863c *e = (UnkElem_0205863c *)PtrSet_w17_Get(&o->set[k]);
        if (e != 0) {
            e->v02(a);
        }
    }
    o->v2a(k);
}

static inline void Update0_0205863c(UnkObj_0205863c *o, s32 a) {
    s32 i;
    o->v29(0);
    for (i = 0; i < o->set[0].count; i++) {
        ((UnkElem_0205863c *)o->set[0].items[i])->v02(a);
    }
    o->v2a(0);
}

extern "C" {

BOOL iSAL1_AudioManager_UpdateChannels(UnkObj_0205863c *o, s32 a) {
    BOOL ret;

    ((void (*)(UnkObj_0205863c *))iSAL1_Item_Update)(o);
    if (o->fc8 == 1) {
        BOOL r = o->v1e();
        if (r) {
            return r;
        }
    }
    ret = FALSE;
    {
        void *ep = 0;
        Update_0205863c(o, 2, a);
        if (ep != 0) ret = TRUE;
    }
    {
        void *ep = 0;
        Update_0205863c(o, 1, a);
        if (ep != 0) ret = TRUE;
    }
    {
        void *ep = 0;
        Update0_0205863c(o, a);
        if (ep != 0) ret = TRUE;
    }
    {
        void *ep = 0;
        Update_0205863c(o, 4, a);
        if (ep != 0) ret = TRUE;
    }
    return ret ? TRUE : FALSE;
}
}

struct Item_02058818 {
    virtual void v00(); virtual void v01();
    virtual void v02(s32 a); /* 0x08 */
};

struct Obj_02058818 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(s32 a); /* 0xa4 */
    virtual void v2a(s32 a); /* 0xa8 */
    u8 pad4[0x5c];
    Item_02058818 **items; /* 0x60 */
    s32 n;                 /* 0x64 */
};

extern "C" BOOL iSAL1_AudioManager_UpdateSceneItems(Obj_02058818 *o, s32 a) {
    u8 fail = FALSE;
    void *ep = 0;
    s32 i;
    o->v29(3);
    for (i = 0; i < o->n; i++) {
        o->items[i]->v02(a);
    }
    o->v2a(3);
    if (ep != 0) {
        fail = TRUE;
    }
    return fail ? TRUE : FALSE;
}

s32 iSAL1_AudioManager_unk_02058864(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc8) = 0;
    return 0;
}

s32 iSAL1_AudioManager_LoadChannelData(u8 *p0, s32 p1, s32 p2) {
    if ((s32)p1 == 0) {
        return 1;
    }
    s32 t0 = ((s32 (*)(...))*(u32 *)(*(u32 *)p0 + 0x80))(p0, p1, p2, *(u32 *)(*(u32 *)p0 + 0x80));
    return t0;
}

s32 iSAL1_AudioManager_LoadChannelDataFile(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))*(u32 *)(*(u32 *)p0 + 0x84))(p0, p1, p2, *(u32 *)(*(u32 *)p0 + 0x84));
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

s32 iSAL1_AudioManager_LoadChannelDataFileImpl(void) {
    return 1;
}

struct UnkObj_020588a0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21();
    virtual void v22(u32 i); /* 0x88 */
    u8 pad4[0x100];
    s32 f104[5];
};

extern "C" s32 iSAL1_AudioManager_CreateLocks(UnkObj_020588a0 *o) {
    u32 i;
    for (i = 0; i < 5; i++) {
        o->v22(i);
        if (o->f104[i] == 0) {
            return 1;
        }
    }
    return 0;
}

s32 iSAL1_AudioManager_Lock(u8 *p0, s32 p1) {
    if ((s32)p1 < 5) {
        s32 t0 = ((s32 (*)(...))*(u32 *)(*(u32 *)p0 + 0x8c))(p0, p1, *(u32 *)(*(u32 *)p0 + 0x8c));
        return t0;
    }
    return 1;
}

s32 iSAL1_AudioManager_Unlock(u8 *p0, s32 p1) {
    if ((s32)p1 < 5) {
        s32 t0 = ((s32 (*)(...))*(u32 *)(*(u32 *)p0 + 0x90))(p0, p1, *(u32 *)(*(u32 *)p0 + 0x90));
        return t0;
    }
    return 0;
}

struct UnkObj_020588f8 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void v25(s32 i); /* 0x94 */
    u8 pad4[0x120];
    s32 f124;
};

extern "C" s32 iSAL1_AudioManager_DestroyLocks(UnkObj_020588f8 *o) {
    s32 i;
    for (i = 0; i < o->f124; i++) {
        o->v25(i);
    }
    return 0;
}

s32 iSAL1_AudioManager_CreateLock(void) {
    return 0;
}

s32 iSAL1_AudioManager_LockImpl(void) {
    return 0;
}

s32 iSAL1_AudioManager_UnlockImpl(void) {
    return 0;
}

s32 iSAL1_AudioManager_DestroyLock(void) {
    return 0;
}

s32 iSAL1_AudioManager_unk_02058934(void) {
    return 0;
}

void iSAL1_AudioManager_unk_02058938(void) {
}

s32 iSAL1_AudioManager_unk_0205893c(void) {
    return 1;
}

s32 iSAL1_AudioManager_unk_02058940(void) {
    return 0;
}

s32 iSAL1_AudioManager_unk_02058944(void) {
    return 0;
}

void iSAL1_AudioManager_OnNoiseStopped(void) {
}

void iSAL1_AudioManager_OnNoiseStarted(void) {
}

void iSAL1_AudioManager_SetMusicVolume(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x93) = p1;
}

s32 iSAL1_AudioManager_AllocSeqHeap(void) {
    return 0;
}

#pragma thumb reset

