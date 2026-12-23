// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

/* C++ only: polymorphic object with vtable iSAL1_AudioManager_vtable (iSAL1_AudioManager_ctor ctor),
   holding five pointer sets at 0x30 (set[k].cur is an iteration cursor). */
struct PtrSet_w17 {
    void **arr;  /* +0 */
    s32 count;   /* +4 */
    s32 cap;     /* +8 */
    s32 cur;     /* +c */
};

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
    PtrSet_w17 set[5];       /* 0x30 */
};

/* iteration helpers (inlined in the originals) */
static inline BOOL PtrSet_w17_Next(PtrSet_w17 *s, s32 *pos) {
    s32 i = ++*pos;
    for (; *pos < s->cap; ++*pos) {
        if (s->arr[i]) { s->cur = i; return TRUE; }
    }
    return FALSE;
}

static inline void *PtrSet_w17_Get(PtrSet_w17 *s) {
    if (s->cur < 0) {
        return 0;
    }
    return s->arr[s->cur];
}
typedef UnkObj_w17 UnkObj_02057228;

extern "C" {
extern u8 iSAL1_AudioManager_vtable[];
void iSAL1_Item_dtorBase(UnkObj_02057228 *o);
void _ZdlPv(void *p);

UnkObj_02057228 *iSAL1_AudioManager_deletingDtor(UnkObj_02057228 *o) {
    *(void **)o = iSAL1_AudioManager_vtable;
    o->v2b();
    o->set[4].arr = 0; o->set[4].count = 0; o->set[4].cap = 0; o->set[4].cur = 0;
    o->set[3].arr = 0; o->set[3].count = 0; o->set[3].cap = 0; o->set[3].cur = 0;
    o->set[2].arr = 0; o->set[2].count = 0; o->set[2].cap = 0; o->set[2].cur = 0;
    o->set[1].arr = 0; o->set[1].count = 0; o->set[1].cap = 0; o->set[1].cur = 0;
    o->set[0].arr = 0; o->set[0].count = 0; o->set[0].cap = 0; o->set[0].cur = 0;
    iSAL1_Item_dtorBase(o);
    _ZdlPv(o);
    return o;
}
}

#pragma thumb reset
