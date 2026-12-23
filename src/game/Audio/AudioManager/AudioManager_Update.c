// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205eb8c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a();
    virtual void v1b(u8 vol);
};

struct UnkStruct_0205eb8c {
    u8 pad0[0xc];
    u8 fc[0x8c - 0xc];
    u32 f8c;
    u32 f90;
};

extern "C" {

extern u8 *gGameData;

UnkObj_0205eb8c *STAudio_GetManager(void);
void STAudio_SetMasterAttenuation(u16 v);
void SpeechPlayer_Update(void *p);
void STAudio_Update(u32 x);
void *iSAudioHeapMan_GetActiveDataHeapId(void);
void *iSAudioHeapMan_GetActiveSramHeapId(void);
void iSAudioHeapMan_GetRemaining(void *p);
void AudioManager_UpdateRevengeMusic(UnkStruct_0205eb8c *p);

void AudioManager_Update(UnkStruct_0205eb8c *p, u32 x) {
    void *a;
    void *b;
    u8 t;
    STAudio_GetManager()->v1b(gGameData[0x11e] * 10);
    t = gGameData[0x11f];
    if (t == 0) {
        STAudio_SetMasterAttenuation(10000);
    } else {
        STAudio_SetMasterAttenuation((10 - t) * 500);
    }
    SpeechPlayer_Update(p->fc);
    STAudio_Update(x);
    if (p->f8c != 0) {
        if (++p->f90 == p->f8c) {
            p->f8c = 0;
        }
    }
    a = iSAudioHeapMan_GetActiveDataHeapId();
    b = iSAudioHeapMan_GetActiveSramHeapId();
    iSAudioHeapMan_GetRemaining(a);
    iSAudioHeapMan_GetRemaining(b);
    AudioManager_UpdateRevengeMusic(p);
}

}

#pragma thumb reset
