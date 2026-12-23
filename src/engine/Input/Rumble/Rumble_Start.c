#include <nitro/types.h>

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 padc[0x3c - 0xc];
    s32 f3c;
} UnkStruct_02114f1c_02037304;

typedef struct {
    s32 pad0[2];
    s32 a[6];
    s32 b[6];
} UnkStruct_02114f20_02037304;

extern u8 *gGameData;
extern UnkStruct_02114f1c_02037304 sRumblePaused;
extern UnkStruct_02114f20_02037304 sRumblePulse;

void VIB_StartPulse(void *);

#pragma thumb on
static inline BOOL check_02037304(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void Rumble_Start(s32 n, s32 v, s32 a2, s32 a3)
{
    s32 i;
    if (gGameData[0x11c] != 0 && sRumblePaused.f0 == 0) {
        sRumblePaused.f4 = n;
        sRumblePaused.f8 = a2;
        sRumblePaused.f3c = a3;
        for (i = 0; i < n; i++) {
            sRumblePulse.a[i] = v;
            sRumblePulse.b[i] = v;
        }
        if (!check_02037304()) {
            VIB_StartPulse(&sRumblePulse);
        }
    }
}
#pragma thumb reset
