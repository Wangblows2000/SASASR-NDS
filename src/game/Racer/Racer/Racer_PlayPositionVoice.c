#include <nitro/types.h>

typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
} UnkStruct_02028c50_obj;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    s32 f78;
} UnkStruct_02105ed0_02028c50;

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
} UnkStruct_02028c50;

typedef struct { const char *name; u8 pad[0x14]; } UnkEntry_02106140;

extern u8 *gRace;
extern UnkStruct_02105ed0_02028c50 data_02105ed0;
extern char data_02106734[];
extern char data_02106464[];
extern UnkEntry_02106140 data_02106140[];
extern UnkEntry_02106140 data_02106144[];
extern void *gAudioManager;

void Debug_Printf(const char *fmt, ...);
u32 AudioUtil_Rand(void);
void AudioUtil_SNPrintf(char *buf, s32 size, const char *fmt, ...);
void AudioManager_QueueSpeech(void *p, char *s);

#pragma thumb on
static inline BOOL IsBoot2_02028c50(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline s32 Abs_02028c50(s32 v)
{
    return v < 0 ? -v : v;
}

#define MAX_02028c50(a, b) ((a) >= (b) ? (a) : (b))

static inline BOOL IsNear_02028c50(UnkStruct_02028c50 *self)
{
    UnkStruct_02028c50_obj *obj = *(UnkStruct_02028c50_obj **)(gRace + 0x48);
    s32 x;
    s32 z;
    s32 y;
    s32 dx, dy, dz;
    if (obj != NULL) {
        x = obj->x;
        y = obj->y;
        z = obj->z;
        dx = Abs_02028c50(x - self->x);
        dy = Abs_02028c50(y - self->y);
        dz = Abs_02028c50(z - self->z);
        if (MAX_02028c50(dx, MAX_02028c50(dy, dz)) > 0x7d0000)
            return FALSE;
    }
    return TRUE;
}

void Racer_PlayPositionVoice(UnkStruct_02028c50 *self, s32 a1)
{
    u8 n;
    s32 v;
    BOOL ok;
    const char *name;
    char buf[0x40];

    if (IsBoot2_02028c50())
        return;
    if (!IsNear_02028c50(self))
        return;
    ok = TRUE;
    v = data_02105ed0.f78;
    n = self->fb99;
    if (a1 != 0) {
        v = data_02105ed0.f74;
        n = self->fb98;
    }
    Debug_Printf(data_02106734, data_02106140[self->f83c].name, a1);
    if (self->fb90 != 0 && self->fb90 < 300)
        ok = FALSE;
    else
        self->fb90 = 1;
    if (n == 0)
        return;
    if (ok && self->faa8 < 300)
        ok = FALSE;
    if (ok) {
        name = data_02106144[self->f83c].name;
        AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, v, AudioUtil_Rand() % n);
        AudioManager_QueueSpeech(gAudioManager, buf);
    }
}
#pragma thumb reset
