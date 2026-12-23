// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Snd_02008e88 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void Enable(s32);
};

struct Obj_02008e88 {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 pad11[0x3c - 0x11];
    s32 f3c;
    s32 f40;
};

struct UnkH_02008e88 {
    u8 pad0[0x4c];
    void *f4c;
};

struct UnkD_02008e88 {
    u8 pad0[0x10];
    u8 f10;
};

extern "C" {

extern void *data_027e018c;
extern void *gAudioManager;
extern UnkH_02008e88 *gRace;
extern UnkD_02008e88 *gScreenFade;

BOOL NetManager_GetWfsShare(void *);
s32 NetManager_GetLinkType(void *);
s32 NetStatus_GetErrorType(void);
void AudioManager_Pause(void *);
Snd_02008e88 *STAudio_GetManager(void);
void STAudio_Play(u32, s32, s32);
void Hud_DisableElement(void *, s32);
void Race_SetTimer(void *, s32, s32);
void Hud_UpdateElements(void *);
void Hud_HideScreen(void *, s32);
void NetErrorMenu_ShowPopup(Obj_02008e88 *);
void Rumble_Stop(void);
void NetStatus_SetIgnoreDisconnects(s32);
void NetManager_Stop(void *);
void NetErrorMenu_Open(Obj_02008e88 *o);

}

#pragma thumb on

void NetErrorMenu_Open(Obj_02008e88 *o)
{
    s32 v;

    if (NetManager_GetWfsShare(data_027e018c)) {
        v = 4;
    } else {
        NetManager_GetLinkType(data_027e018c);
        v = 10;
    }
    o->f3c = v;
    switch (NetManager_GetLinkType(data_027e018c)) {
    case 0:
    default:
        v = 0;
        break;
    case 1:
    case 2:
        v = 1;
        break;
    case 3:
        v = 2;
        break;
    }
    o->f40 = v;
    o->f6 = NetStatus_GetErrorType() == 7 ? 1 : 0;
    AudioManager_Pause(gAudioManager);
    STAudio_GetManager()->Enable(1);
    STAudio_Play(0x46987907, 0, 0);
    o->f4 = 0;
    o->f5 = 1;
    o->fc = NetManager_GetLinkType(data_027e018c);
    Hud_DisableElement(gRace->f4c, 0);
    Race_SetTimer(gRace, 0, 0);
    Hud_UpdateElements(gRace->f4c);
    gScreenFade->f10 = 1;
    Hud_HideScreen(gRace->f4c, 0);
    NetErrorMenu_ShowPopup(o);
    Rumble_Stop();
    o->f8 = 6;
    if (o->f6 == 0) {
        o->f8 = 0x78;
    }
    if (o->fc != 3) {
        NetStatus_SetIgnoreDisconnects(1);
        NetManager_Stop(data_027e018c);
        o->f10 = 1;
    }
}

#pragma thumb reset
