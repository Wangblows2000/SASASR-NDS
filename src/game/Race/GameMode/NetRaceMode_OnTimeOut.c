#include <nitro/types.h>

#pragma thumb on

extern u8 *gRace;
extern u8 *gRacers[];
BOOL Racer_IsDisconnected(u8 *);
void Race_CountStillRacing(u8 *);
void Racer_AddRaceTime(u8 *, s32);
void Racer_FinishRace(u8 *, s32, s32);

void NetRaceMode_OnTimeOut(void) {
    s32 pass;
    u8 flags[4];
    s32 cnt;
    u32 maxv;
    u8 *e;
    s32 i;

    for (pass = 0; pass < 2; pass++) {
        cnt = 0;
        maxv = 0;
        for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
            e = gRacers[i];
            if (pass == 0) {
                flags[i] = (e[0xacc] == 0 && !Racer_IsDisconnected(e)) ? TRUE : FALSE;
            } else {
                u8 *f = &flags[i];
                *f = e[0xacc] == 0 ? TRUE : FALSE;
            }
            if (flags[i]) {
                cnt++;
            } else if (e[0xacc] != 0 && maxv < *(u32 *)(e + 0xaa8)) {
                maxv = *(u32 *)(e + 0xaa8);
            }
        }
        Race_CountStillRacing(gRace);
        if (cnt > 0) {
            for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
                e = gRacers[i];
                if (flags[i]) {
                    Racer_AddRaceTime(e, maxv + *(s32 *)(e + 0xb58) * 100 - *(s32 *)(e + 0xaa8));
                    Racer_FinishRace(e, 0, 1);
                }
            }
        }
    }
}

#pragma thumb reset
