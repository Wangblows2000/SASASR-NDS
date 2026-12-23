// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_02021814 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32();
    u32 f4;
    u8 *f8;
};

extern "C" {

extern u8 *gRace;
s32 Race_CountStillRacing(void *);
void MissionEndMessages_Update(void *, BOOL);

void MissionRaceMode_UpdateFinished(UnkStruct_02021814 *p) {
    s32 r = Race_CountStillRacing(gRace);
    if (p->f8[0xacc] != 0) {
        r = 0;
    }
    MissionEndMessages_Update(*(void **)(gRace + 0x5c), r != 0);
    p->v32();
}

}

#pragma thumb reset
