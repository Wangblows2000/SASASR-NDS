#ifndef W17_OBJ57_H
#define W17_OBJ57_H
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
#endif
