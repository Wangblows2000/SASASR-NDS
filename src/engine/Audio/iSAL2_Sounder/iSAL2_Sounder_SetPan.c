// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVal_0205c0f0 {
    s32 v;
    UnkVal_0205c0f0(const UnkVal_0205c0f0 &o) : v(o.v) {}
};

struct UnkObj_0205c0f0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual BOOL v9(UnkVal_0205c0f0 a);
};

struct UnkStruct_0205c0f0_sub {
    u8 pad0[0x54];
    u16 f54;
};

struct UnkStruct_0205c0f0 {
    u8 pad0[0x34];
    UnkStruct_0205c0f0_sub *f34;
    u8 pad38[0xcc - 0x38];
    UnkObj_0205c0f0 *fcc;
    UnkObj_0205c0f0 *fd0;
};

extern "C" {

void iSAL1_PlaybackItem_SetPan(UnkStruct_0205c0f0 *p, UnkVal_0205c0f0 a);
u32 iSAL1_Channel_GetPlaybackType(UnkObj_0205c0f0 *o);
u32 iSAL1_PlaybackItem_GetPlaybackType(UnkObj_0205c0f0 *o);

BOOL iSAL2_Sounder_SetPan(UnkStruct_0205c0f0 *p, UnkVal_0205c0f0 h) {
    iSAL1_PlaybackItem_SetPan(p, h);
    if (p->fcc != NULL) {
        if (p->f34->f54 > 1) {
            return TRUE;
        }
        switch (iSAL1_Channel_GetPlaybackType(p->fcc)) {
        case 0:
        case 2: {
            return p->fcc->v9(h);
        }
        case 1:
        case 3:
            return TRUE;
        }
    } else if (p->fd0 != NULL) {
        switch (iSAL1_PlaybackItem_GetPlaybackType(p->fd0)) {
        case 0:
        case 2: {
            return p->fd0->v9(h);
        }
        case 1:
        case 3:
            return TRUE;
        }
    }
    return FALSE;
}

}

#pragma thumb reset
