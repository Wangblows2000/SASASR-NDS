#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
} UnkStruct_0210a51c;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u32 f8;
    u8 padc[0x18 - 0xc];
    void *f18;
    void *f1c;
    u32 f20;
    u8 pad24[0x78 - 0x24];
    u32 f78;
    u32 f7c;
    u8 pad80[0x8c - 0x80];
    u32 f8c;
    u32 f90;
    u8 pad94[0x8148 - 0x94];
    u32 f8148;
    u32 f814c;
    u32 f8150;
    u8 f8154;
} UnkStruct_0205eae4;

extern char data_0210a594[];
extern u8 data_0210a59c[];
extern char data_0210a5fc[];
extern UnkStruct_0210a51c sAudioManagerStatics;
extern u8 data_0210a604[];

u32 Audio_HashString(const char *s);
void Debug_Printf(const void *fmt, ...);
s32 STAudio_Create(u32 a, const char *name, s32 c);
void *STAudio_GetManager(void);
void *Audio_Alloc(u32 a, u32 b, u32 c);
void STAudio_LoadXml(void *p);
void STAudio_StartGameHeaps(void);

static inline BOOL check_0205eae4(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void AudioManager_Init(UnkStruct_0205eae4 *p) {
    u32 h = Audio_HashString(data_0210a594);
    if (h != 0xb7a447eb) {
        Debug_Printf(data_0210a59c, 0xb7a447eb, h);
    }
    p->f4 = 0;
    p->f8 = 0;
    STAudio_Create(8, data_0210a5fc, 0);
    p->f18 = STAudio_GetManager();
    p->f78 = sAudioManagerStatics.f10;
    p->f7c = sAudioManagerStatics.f14;
    p->f1c = Audio_Alloc(1, 0x8000, 1);
    if (p->f1c != NULL) {
        p->f20 = 0x8000;
    }
    if (!check_0205eae4()) {
        STAudio_LoadXml(data_0210a604);
    }
    STAudio_StartGameHeaps();
    p->f8148 = 0;
    p->f814c = 0;
    p->f8150 = 0;
    p->f8c = 0;
    p->f90 = 0;
    p->f8154 = 0;
}

#pragma thumb reset
