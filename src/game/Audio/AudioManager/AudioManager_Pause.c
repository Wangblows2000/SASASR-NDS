// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205ee58 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();
};

struct UnkSys_0205ee58 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(s32 a);
    virtual u8 v29();
};

struct UnkIter_0205ee58 {
    UnkObj_0205ee58 **arr;
    u32 f4;
    s32 count;
    s32 idx;
};

struct UnkStruct_0205ee58 {
    u8 pad0[0xc];
    UnkObj_0205ee58 *fc;
    u8 pad10[0x88 - 0x10];
    u8 f88;
    u8 pad89[0x8154 - 0x89];
    u8 f8154;
};

extern "C" {

extern u32 gSounderTypeId;
extern u32 gSounderGroupTypeId;

UnkIter_0205ee58 *STAudio_GetSceneItems(void);
u32 iSAL1_Item_GetTypeId(UnkObj_0205ee58 *o);
UnkSys_0205ee58 *STAudio_GetManager(void);

}

static inline UnkObj_0205ee58 *Get_0205ee58(UnkIter_0205ee58 *it) {
    if (it->idx < 0) {
        return 0;
    }
    return it->arr[it->idx];
}

static inline BOOL Next_0205ee58(UnkIter_0205ee58 *it) {
    s32 i = ++it->idx;
    while (it->idx < it->count) {
        if (it->arr[i] != NULL) {
            it->idx = i;
            return TRUE;
        }
        it->idx++;
    }
    return FALSE;
}

extern "C" void AudioManager_Pause(UnkStruct_0205ee58 *p) {
    UnkIter_0205ee58 *it = STAudio_GetSceneItems();
    u32 a, b;
    it->idx = -1;
    a = gSounderTypeId;
    b = gSounderGroupTypeId;
    while (Next_0205ee58(it)) {
        UnkObj_0205ee58 *o = Get_0205ee58(it);
        if (o != NULL) {
            u32 t = iSAL1_Item_GetTypeId(o);
            if (t == a || t == b) {
                o->v15();
            }
        }
    }
    if (p->f88 == 0) {
        p->f88 = 1;
        if (p->fc != NULL) {
            p->fc->v15();
        }
    }
    p->f8154 = STAudio_GetManager()->v29();
    if (p->f8154 == 0) {
        STAudio_GetManager()->v28(1);
    }
}

#pragma thumb reset
