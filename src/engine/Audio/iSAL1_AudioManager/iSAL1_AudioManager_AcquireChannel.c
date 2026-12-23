// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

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

struct UnkObj_02057ce4 {
    u8 pad0[0x30];
    UnkItem_02057ce4 **arr;
    s32 count;
    s32 cap;
    s32 cur;
    u8 pad40[0x48];
    u16 f88;
};

extern "C" {
BOOL iSAL1_Channel_GetState(UnkItem_02057ce4 *p);
}

static inline UnkItem_02057ce4 *get_02057ce4(UnkObj_02057ce4 *o, s32 i) {
    if (i < 0) return 0;
    if (i >= o->cap) return 0;
    return o->arr[i];
}

extern "C" s32 iSAL1_AudioManager_AcquireChannel(UnkObj_02057ce4 *o, UnkItem_02057ce4 **out) {
    s16 n = (s16)o->count;
    UnkItem_02057ce4 *found = 0;
    s16 j;
    for (j = 0; j < n; j++) {
        s16 idx = (s16)((j + o->f88) % n);
        UnkItem_02057ce4 *e = get_02057ce4(o, idx);
        if (e != 0 && !iSAL1_Channel_GetState(e)) {
            found = e;
            o->f88 = (idx + 1) % n;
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

#pragma thumb reset
