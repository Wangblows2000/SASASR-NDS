// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkSys_0205f0a8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a);
};

struct UnkStruct_0205f0a8 {
    u8 pad0[0x8148];
    s32 state;
    u32 snd;
    s32 count;
};

extern "C" {

extern u8 *gGameData;

void STAudio_SetVolume(u32 snd, u16 vol);
void STAudio_Play(u32 snd, s32 a, s32 b);
void STAudio_Stop(u32 snd);
UnkSys_0205f0a8 *STAudio_GetManager(void);

static inline s32 GetVol_0205f0a8(void) {
    u8 v = gGameData[0x11f];
    if (v == 0) {
        return 10000;
    }
    return (u16)((10 - v) * 300);
}

void AudioManager_UpdateRevengeMusic(UnkStruct_0205f0a8 *p) {
    s32 base;
    u16 vol;
    switch (p->state) {
    case 0:
        break;
    case 1:
        p->count = 0;
        STAudio_SetVolume(p->snd, GetVol_0205f0a8());
        STAudio_Play(p->snd, 0, 1);
        STAudio_GetManager()->v26(0);
        p->state = 2;
        break;
    case 2:
        break;
    case 3:
        p->count++;
        base = GetVol_0205f0a8();
        vol = base + p->count * 0x25;
        if (vol > 10000) {
            vol = 10000;
        }
        STAudio_SetVolume(p->snd, vol);
        STAudio_GetManager()->v26(0);
        if (p->count == 0x50) {
            vol = base + 3000;
            if (vol > 10000) {
                vol = 10000;
            }
            STAudio_SetVolume(p->snd, vol);
            STAudio_Stop(p->snd);
            STAudio_GetManager()->v26(0x46);
            p->snd = 0;
            p->state = 0;
        }
        break;
    }
}

}

#pragma thumb reset
