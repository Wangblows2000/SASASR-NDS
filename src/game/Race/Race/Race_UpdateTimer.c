// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct VObj_020312bc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

struct Racer_020312bc {
    u8 pad0[0xacc];
    u8 facc;
};

struct UnkStruct_020312bc {
    u8 pad0[0x60];
    VObj_020312bc *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x7c4 - 0x778];
    u32 f7c4;
};

extern "C" {
extern void *data_027e018c;
extern Racer_020312bc *gRacers[];
BOOL NetManager_GetLinkType(void *mgr);
void Race_UpdateNetTimer(UnkStruct_020312bc *p);
void STAudio_SetFreqOffset(u32 id, s32 *v);
void STAudio_PlayNext(u32 id, s32 a);
}

#pragma thumb on

static inline s32 CountActive_020312bc(UnkStruct_020312bc *p)
{
    s32 i;
    s32 cnt = 0;
    for (i = 0; i < p->f774; i++) {
        if (gRacers[i]->facc == 0)
            cnt++;
    }
    return cnt;
}

extern "C" void Race_UpdateTimer(UnkStruct_020312bc *p)
{
    s32 cnt;
    s32 i;
    BOOL fire;
    s32 vol;
    if (NetManager_GetLinkType(data_027e018c)) {
        Race_UpdateNetTimer(p);
        return;
    }
    if (CountActive_020312bc(p) == 0)
        return;
    if (p->f7c4 == 0)
        return;
    if (--p->f7c4 == 0)
        p->f60->v8();
    fire = FALSE;
    vol = 0x1000;
    if (p->f7c4 <= 600) {
        if (p->f7c4 > 300) {
            if (p->f7c4 % 60 == 0)
                fire = TRUE;
        } else if (p->f7c4 > 150) {
            if (p->f7c4 % 30 == 0) {
                fire = TRUE;
                vol = 0x119a;
            }
        } else {
            if (p->f7c4 % 15 == 0) {
                fire = TRUE;
                vol = 0x1333;
            }
        }
    }
    if (fire) {
        s32 v = vol;
        STAudio_SetFreqOffset(0x154b07a0, &v);
        STAudio_PlayNext(0x154b07a0, 0);
    }
}

#pragma thumb reset
