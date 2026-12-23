#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    u8 pad4[0x14];
} UnkTab_020260b4;

typedef struct {
    s32 f0;
    s32 f4;
} UnkPos_020260b4;

typedef struct {
    u8 pad0[0x28];
    u32 f28;
} UnkSnd_020260b4;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} UnkG_020260b4;

typedef struct {
    u8 pad0[0x834];
    s32 f834;
    u8 pad838[4];
    s32 f83c;
    u8 pad840[0xb64 - 0x840];
    u32 fb64;
    u32 fb68;
    u32 fb6c;
    u8 padb70[0xb80 - 0xb70];
    s32 fb80;
    s32 fb84;
    s32 fb88;
    s32 fb8c;
} UnkStruct_020260b4;

extern char data_02106484[];
extern char data_0210648c[];
extern UnkTab_020260b4 data_02106140[];
extern char data_0210649c[];
extern char data_021064a8[];
extern char data_021064b0[];
extern char data_021064b8[];
extern u32 gSounderGroupTypeId;
extern UnkG_020260b4 data_02105ed0;

void STAudio_LoadXml(const char *);
void AudioUtil_SPrintf(char *, const char *, ...);
u32 Audio_HashString(const char *);
void STAudio_SetParameter(u32, u32, s32 *);
UnkSnd_020260b4 *STAudio_FindSounder(u32);
BOOL iSAL2_SounderGroup_GetPerfType(UnkSnd_020260b4 *);
UnkPos_020260b4 *iSAL2_SounderGroup_GetPerfParams(UnkSnd_020260b4 *);

void Racer_InitSounds(UnkStruct_020260b4 *p) {
    char buf[0x20];
    s32 v1;
    s32 v0;
    UnkSnd_020260b4 *q;

    if (p->f834 != 0) {
        return;
    }
    STAudio_LoadXml(data_02106484);
    STAudio_LoadXml(data_0210648c);
    AudioUtil_SPrintf(buf, data_0210649c, data_02106140[p->f83c].f0);
    STAudio_LoadXml(buf);
    AudioUtil_SPrintf(buf, data_021064a8, data_02106140[p->f83c].f0);
    p->fb68 = Audio_HashString(buf);
    AudioUtil_SPrintf(buf, data_021064b0, data_02106140[p->f83c].f0);
    p->fb64 = Audio_HashString(buf);
    AudioUtil_SPrintf(buf, data_021064b8, data_02106140[p->f83c].f0);
    p->fb6c = Audio_HashString(buf);
    v1 = 0x7d0000;
    STAudio_SetParameter(p->fb68, 0, &v1);
    v0 = 0x7d0000;
    STAudio_SetParameter(p->fb64, 0, &v0);
    q = STAudio_FindSounder(p->fb64);
    if (q != NULL && gSounderGroupTypeId == q->f28 && !iSAL2_SounderGroup_GetPerfType(q)) {
        UnkPos_020260b4 *r = iSAL2_SounderGroup_GetPerfParams(q);
        s32 a = r->f0;
        p->fb80 = a;
        p->fb84 = r->f4 - data_02105ed0.f10 - a;
    }
    p->fb88 = 0x3e8000;
    p->fb8c = 0x1000;
}

#pragma thumb reset
