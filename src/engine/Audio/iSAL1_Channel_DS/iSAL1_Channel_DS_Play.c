// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkEntry_0205a388 {
    u8 pad0[0x34];
    void *f34;
    u32 f38;
    u8 pad3c[0x1b];
    u8 f57;
    u8 pad58[2];
    s8 f5a;
};

struct UnkObj_0205a388 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11(); /* 0x44 */
    virtual void v12(); /* 0x48 */
    u8 pad4[0x30];
    UnkEntry_0205a388 *f34;
    u8 pad38[0x4c];
    u8 f84;
    u8 pad85[0xf];
    s8 f94;
    u8 pad95;
    s16 f96;
    s16 f98;
    u8 pad9a[2];
    u32 f9c;
};

extern "C" {
s32 iSAL1_Channel_Play(UnkObj_0205a388 *o);
void SND_SetupChannelPcm(s32 ch, s32 fmt, void *data, s32 loop, s32 a, u32 len, u8 vol, s32 b, u32 timer, s32 pan);
void SND_FlushCommand(s32 a);
void SND_StartTimer(s32 mask, s32 a, s32 b, s32 c);

s32 iSAL1_Channel_DS_Play(UnkObj_0205a388 *o) {
    UnkEntry_0205a388 *e;
    s32 fmt;
    void *data;
    s32 r = iSAL1_Channel_Play(o);
    if (r != 0) {
        return r;
    }
    e = o->f34;
    fmt = 2;
    switch (e->f5a) {
    case 7:
        fmt = 0;
        break;
    case 8:
        fmt = 1;
        break;
    case 9:
        break;
    }
    data = e->f34;
    o->v12();
    o->v11();
    SND_SetupChannelPcm(o->f94, fmt, data, o->f84 ? 1 : 2, 1, (o->f34->f38 >> 2) - 1, o->f98, 0, o->f9c, o->f96);
    SND_FlushCommand(0);
    if (!o->f34->f57) {
        SND_StartTimer(1 << o->f94, 0, 0, 0);
    }
    return 0;
}
}

#pragma thumb reset
