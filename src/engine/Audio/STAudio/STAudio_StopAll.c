// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205e270 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14();
};

struct UnkIter_0205e270 {
    UnkObj_0205e270 **arr;
    u32 f4;
    s32 count;
    s32 idx;
};

struct UnkMgr_0205e270 {
    u8 pad0[0x60];
    UnkIter_0205e270 it;
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    UnkMgr_0205e270 *f4;
};

extern "C" {

extern UnkStruct_02118b74 sOwnsSramMemory;
extern char data_0210a478[];
extern char data_0210a488[];

u32 iSAL1_Item_GetTypeId(UnkObj_0205e270 *o);
u32 Audio_HashString(const char *s);

}

static inline UnkObj_0205e270 *Get_0205e270(UnkIter_0205e270 *it) {
    if (it->idx < 0) {
        return 0;
    }
    return it->arr[it->idx];
}

static inline BOOL Next_0205e270(UnkIter_0205e270 *it) {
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

extern "C" s32 STAudio_StopAll(void) {
    UnkMgr_0205e270 *mgr = sOwnsSramMemory.f4;
    UnkIter_0205e270 *it;
    if (mgr == NULL) {
        return 1;
    }
    it = (mgr == NULL) ? 0 : &mgr->it;
    if (it != NULL) {
        it->idx = -1;
        while (Next_0205e270(it) == TRUE) {
            UnkObj_0205e270 *o = Get_0205e270(it);
            u32 t = iSAL1_Item_GetTypeId(o);
            u32 a = Audio_HashString(data_0210a478);
            u32 b = Audio_HashString(data_0210a488);
            if (t == a || t == b) {
                o->v14();
            }
        }
    }
    return 0;
}

#pragma thumb reset
