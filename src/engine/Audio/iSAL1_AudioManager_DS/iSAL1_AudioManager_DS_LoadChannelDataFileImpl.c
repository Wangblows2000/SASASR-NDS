#include <nitro/types.h>

typedef struct {
    u8 pad0[0x50];
    char *f50;
    u8 pad54[3];
    u8 f57;
    u8 pad58;
    s8 f59;
} UnkEntry_02059d0c;

extern char data_02109adc[];
extern char data_02109ae0[];
extern char data_02109ae4[];
BOOL iSAL1_AudioManager_LoadChannelDataFileImpl(void *o);
u32 AudioUtil_StrLen(const char *s);
void *Audio_Alloc(s32 a, s32 size, s32 b);
void AudioUtil_StrCpy(char *dst, const char *src);
char *AudioUtil_StrStr(const char *s, const char *sub);
void AudioUtil_MemCpy(char *dst, const char *src, s32 n);
s32 iSAL1_AudioManager_DS_LoadDsw(void *o, UnkEntry_02059d0c *e);
s32 iSAL1_AudioManager_DS_SetupDss(void *o, UnkEntry_02059d0c *e);

#pragma thumb on
s32 iSAL1_AudioManager_DS_LoadChannelDataFileImpl(void *o, UnkEntry_02059d0c *e, const char *name) {
    if (!iSAL1_AudioManager_LoadChannelDataFileImpl(o)) {
        return 0;
    }
    if (name != NULL) {
        e->f50 = Audio_Alloc(1, AudioUtil_StrLen(name) + 1, 0);
        if (e->f50 != NULL) {
            AudioUtil_StrCpy(e->f50, name);
        }
    }
    if (e->f59 == 1) {
        const char *ext;
        char *p;
        if (e->f57) {
            e->f59 = 12;
            ext = data_02109adc;
        } else {
            e->f59 = 11;
            ext = data_02109ae0;
        }
        p = AudioUtil_StrStr(e->f50, data_02109ae4);
        if (p != NULL) {
            AudioUtil_MemCpy(p + 1, ext, 3);
        }
    }
    switch (e->f59) {
    case 11:
        return iSAL1_AudioManager_DS_LoadDsw(o, e);
    case 12:
        return iSAL1_AudioManager_DS_SetupDss(o, e);
    }
    return 0;
}
#pragma thumb reset
