// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02059a84 {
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
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(s32 a); /* 0xcc */
    u8 pad4[0x20c];
    s32 f210;
    u8 pad214[4];
    u16 f218;
};

extern "C" {
void iSAL1_AudioManager_Init(UnkObj_02059a84 *o);
void SND_Init(void);
void SND_LockChannel(s32 a, s32 b);
void NNS_SndInit(void);

s32 iSAL1_AudioManager_DS_Init(UnkObj_02059a84 *o) {
    iSAL1_AudioManager_Init(o);
    SND_Init();
    SND_LockChannel(0xff00, 0);
    o->v33(0x100);
    NNS_SndInit();
    o->f210 = 0;
    o->f218 = 0x7f;
    return 0;
}
}

#pragma thumb reset
