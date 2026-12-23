// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkRacer_02030c44 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(BOOL);
    u8 pad4[0x7e8 - 4];
    u8 f7e8;
};

struct UnkCamSt_02030c44 {
    u8 pad0[9];
    u8 f9;
    u8 padA[0x10 - 0xa];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1c;
};

struct UnkCam_02030c44 {
    u8 pad0[4];
    UnkCamSt_02030c44 *f4;
    u8 pad8[0x24 - 8];
    UnkRacer_02030c44 *f24;
};

struct UnkStruct_02030c44 {
    u8 pad0[0x48];
    UnkCam_02030c44 *f48;
    u8 pad4c[0x26c - 0x4c];
    s32 f26c;
    u8 pad270[0x774 - 0x270];
    s32 f774;
    u8 pad778[4];
    s32 f77c;
};

extern "C" {

extern UnkRacer_02030c44 *gRacers[];
extern void *data_027e018c;

void CameraManager_SetCamera(UnkCam_02030c44 *, s32, s32);
void CameraManager_ResetCurrent(UnkCam_02030c44 *);
BOOL NetManager_GetLinkType(void *);

void Race_SetState(UnkStruct_02030c44 *o, s32 mode)
{
    s32 i;
    UnkCamSt_02030c44 *st;
    if (o->f77c != mode) {
        o->f77c = mode;
        if (mode == 3) {
            if (o->f26c != 0) {
                CameraManager_SetCamera(o->f48, 1, 0);
                st = o->f48->f4;
                st->f9 = 0;
                st->f10 = 0;
                st->f18 = 0;
                st->f1c = -1;
                CameraManager_ResetCurrent(o->f48);
            }
            for (i = 0; i < o->f774; i++) {
                if (gRacers[i] != o->f48->f24) {
                    gRacers[i]->v14(FALSE);
                    if (NetManager_GetLinkType(data_027e018c)) {
                        gRacers[i]->f7e8 = 0;
                    }
                }
            }
        }
    }
}

}

#pragma thumb reset
