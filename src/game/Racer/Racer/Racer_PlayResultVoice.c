#include <nitro/types.h>

typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
} UnkStruct_02028f58_obj;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    s32 f78;
    s32 f7c;
} UnkStruct_02105ed0_02028f58;

typedef struct {
    u8 pad0[4];
    s32 x;
    s32 y;
    s32 z;
    u8 pad10[0x83c - 0x10];
    s32 f83c;
    u8 pad840[0xaa8 - 0x840];
    u32 faa8;
    u8 padaac[0xb90 - 0xaac];
    u32 fb90;
    u8 padb94[0xb98 - 0xb94];
    u8 fb98;
    u8 fb99;
    u8 fb9a;
    u8 fb9b;
} UnkStruct_02028f58;

typedef struct { const char *name; u8 pad[0x14]; } UnkEntry_02106140;

extern u8 *gRace;
extern UnkStruct_02105ed0_02028f58 data_02105ed0;
extern s32 data_02105f50;
extern char data_02106464[];
extern UnkEntry_02106140 data_02106144[];
extern void *gAudioManager;

u32 AudioUtil_Rand(void);
void AudioUtil_SNPrintf(char *buf, s32 size, const char *fmt, ...);
void AudioManager_QueueSpeech(void *p, char *s);

#pragma thumb on
static inline BOOL IsBoot2_02028f58(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline s32 Abs_02028f58(s32 v)
{
    return v < 0 ? -v : v;
}

#define MAX_02028f58(a, b) ((a) >= (b) ? (a) : (b))

static inline BOOL IsNear_02028f58(UnkStruct_02028f58 *self)
{
    UnkStruct_02028f58_obj *obj = *(UnkStruct_02028f58_obj **)(gRace + 0x48);
    s32 x;
    s32 z;
    s32 y;
    s32 dx, dy, dz;
    if (obj != NULL) {
        x = obj->x;
        y = obj->y;
        z = obj->z;
        dx = Abs_02028f58(x - self->x);
        dy = Abs_02028f58(y - self->y);
        dz = Abs_02028f58(z - self->z);
        if (MAX_02028f58(dx, MAX_02028f58(dy, dz)) > 0x7d0000)
            return FALSE;
    }
    return TRUE;
}

void Racer_PlayResultVoice(UnkStruct_02028f58 *self, s32 a1)
{
    const char *name;
    s32 v;
    u8 n;
    char buf[0x40];

    if (IsBoot2_02028f58())
        return;
    if (!IsNear_02028f58(self))
        return;
    name = data_02106144[self->f83c].name;
    v = data_02105ed0.f7c;
    n = self->fb9a;
    if (a1 == 0) {
        v = data_02105f50;
        n = self->fb9b;
    }
    if (n != 0) {
        AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, v, AudioUtil_Rand() % n);
        AudioManager_QueueSpeech(gAudioManager, buf);
    }
}
#pragma thumb reset
