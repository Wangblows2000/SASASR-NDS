// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVal_0205c098 {
    s32 v;
    UnkVal_0205c098(const UnkVal_0205c098 &o) : v(o.v) {}
};

struct UnkObj_0205c098 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual BOOL v7(UnkVal_0205c098 a);
};

struct UnkStruct_0205c098 {
    u8 pad0[0xcc];
    UnkObj_0205c098 *fcc;
    UnkObj_0205c098 *fd0;
};

extern "C" {

void iSAL1_PlaybackItem_SetFreqOffset(UnkStruct_0205c098 *p, UnkVal_0205c098 a);

BOOL iSAL2_Sounder_SetFreqOffset(UnkStruct_0205c098 *p, UnkVal_0205c098 h) {
    iSAL1_PlaybackItem_SetFreqOffset(p, h);
    if (p->fd0 != NULL) {
        if (p->fd0->v7(h)) {
            return TRUE;
        }
    }
    if (p->fcc != NULL) {
        if (p->fcc->v7(h)) {
            return TRUE;
        }
    }
    return FALSE;
}

}

#pragma thumb reset
