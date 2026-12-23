// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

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
