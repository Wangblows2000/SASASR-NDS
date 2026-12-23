#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"

#pragma thumb on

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
        for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
            e = (u8 *)gRacers[i];
            if (pass == 0) {
                flags[i] = (e[0xacc] == 0 && !Racer_IsDisconnected((s32)e)) ? TRUE : FALSE;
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
        Race_CountStillRacing((Race *)(*(u8 * *)&gRace));
        if (cnt > 0) {
            for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
                e = (u8 *)gRacers[i];
                if (flags[i]) {
                    Racer_AddRaceTime((Racer *)e, maxv + *(s32 *)(e + 0xb58) * 100 - *(s32 *)(e + 0xaa8));
                    Racer_FinishRace((Racer *)e, 0, 1);
                }
            }
        }
    }
}

void NetRaceMode_WriteRacerState(void *p0, UnkStruct_Bits3c *p1, u8 *e) {
    p1->b0 = e[0xacc];
    p1->b1 = e[0xacd] == 0;
    p1->c = (u8)*(u32 *)(e + 0xac0);
}

static inline BOOL Flag_02023df0(const Src_02023df0 *s)
{
    return s->b14 ? TRUE : FALSE;
}

void NetRaceMode_ReadRacerState(void *unused, Src_02023df0 *s, Racer *p)
{
    if (p->isFinished == 0 && s->f3c_0)
        ((void (*)(Racer *, s32, s32))Racer_FinishRace)(p, s->f3c_1 ? 0 : 1, 1);
    p->completedLaps = s->f3c_2;
    if (Flag_02023df0(s) != FALSE)
        Racer_CreditRammer(p, 0);
}

s32 NetEliminatorMode_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)p0 = (u32)NetEliminatorMode_vtable;
    return (s32)p0;
}

#pragma thumb reset

