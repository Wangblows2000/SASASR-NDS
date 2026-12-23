// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkObj_0205ef24 {
    W18_VTABLE
};

struct UnkSnd_0205ef24 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(u32 a);
};

struct UnkIter_0205ef24 {
    UnkObj_0205ef24 **arr;
    u32 f4;
    s32 count;
    s32 idx;
};

struct UnkStruct_0205ef24 {
    u8 pad0[0xc];
    UnkObj_0205ef24 *fc;
    u8 pad10[0x88 - 0x10];
    u8 f88;
    u8 pad89[0x8154 - 0x89];
    u8 f8154;
};

extern "C" {

extern u32 gSounderTypeId;
extern u32 gSounderGroupTypeId;

UnkIter_0205ef24 *STAudio_GetSceneItems(void);
u32 iSAL1_Item_GetTypeId(UnkObj_0205ef24 *o);
UnkSnd_0205ef24 *STAudio_GetManager(void);

}

static inline UnkObj_0205ef24 *Get_0205ef24(UnkIter_0205ef24 *it) {
    if (it->idx < 0) {
        return 0;
    }
    return it->arr[it->idx];
}

static inline BOOL Next_0205ef24(UnkIter_0205ef24 *it) {
    s32 i = ++it->idx;
    while (it->idx < it->count) {
        if (it->arr[i] != 0) {
            it->idx = i;
            return TRUE;
        }
        it->idx++;
    }
    return FALSE;
}

extern "C" void AudioManager_Resume(UnkStruct_0205ef24 *p) {
    UnkIter_0205ef24 *it = STAudio_GetSceneItems();
    u32 a;
    u32 b;
    it->idx = -1;
    a = gSounderTypeId;
    b = gSounderGroupTypeId;
    while (Next_0205ef24(it)) {
        UnkObj_0205ef24 *o = Get_0205ef24(it);
        if (o != 0) {
            u32 t = iSAL1_Item_GetTypeId(o);
            if (t == a || t == b) {
                o->v20();
            }
        }
    }
    if (p->f88) {
        p->f88 = 0;
        if (p->fc != 0) {
            p->fc->v20();
        }
    }
    if (p->f8154 == 0) {
        STAudio_GetManager()->v1c(0);
    }
}

#pragma thumb reset
