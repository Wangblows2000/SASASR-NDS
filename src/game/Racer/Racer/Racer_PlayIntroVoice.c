#include <nitro/types.h>

typedef struct {
    const char *name;
    u8 pad4[0x14];
} Ent_02029038;

typedef struct {
    u8 pad0[0x83c];
    s32 f83c;
    u8 pad840[0xb9d - 0x840];
    u8 fb9d;
} UnkStruct_02029038;

extern Ent_02029038 data_02106144[];
extern u32 data_02105f50[];
extern char data_02106464[];
extern void *gAudioManager;
u32 AudioUtil_Rand(void);
void AudioUtil_SNPrintf(char *buf, s32 size, const char *fmt, ...);
void AudioManager_QueueSpeech(void *a, const char *s);

#pragma thumb on

static inline BOOL IsTwo_02029038(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void Racer_PlayIntroVoice(UnkStruct_02029038 *p)
{
    char buf[0x40];
    u8 n;
    const char *name;
    if (IsTwo_02029038())
        return;
    n = p->fb9d;
    if (n == 0)
        return;
    name = data_02106144[p->f83c].name;
    AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, data_02105f50[2], AudioUtil_Rand() % n);
    AudioManager_QueueSpeech(gAudioManager, buf);
}

#pragma thumb reset
