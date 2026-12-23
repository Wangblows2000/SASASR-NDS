#include <nitro/types.h>

typedef struct {
    u8 pad0[0x38];
    u32 b0 : 14;
    u32 b14 : 1;
    u32 b15 : 17;
    u8 f3c_0 : 1;
    u8 f3c_1 : 1;
    u8 f3c_2 : 4;
    u8 f3c_6 : 2;
} Src_02023df0;

typedef struct {
    u8 pad0[0xac0];
    s32 fac0;
    u8 pad_ac4[0xacc - 0xac4];
    u8 facc;
} UnkStruct_02023df0;

void Racer_FinishRace(UnkStruct_02023df0 *p, s32 a, s32 b);
void Racer_CreditRammer(UnkStruct_02023df0 *p, s32 a);

#pragma thumb on

static inline BOOL Flag_02023df0(const Src_02023df0 *s)
{
    return s->b14 ? TRUE : FALSE;
}

void NetRaceMode_ReadRacerState(void *unused, Src_02023df0 *s, UnkStruct_02023df0 *p)
{
    if (p->facc == 0 && s->f3c_0)
        Racer_FinishRace(p, s->f3c_1 ? 0 : 1, 1);
    p->fac0 = s->f3c_2;
    if (Flag_02023df0(s) != FALSE)
        Racer_CreditRammer(p, 0);
}

#pragma thumb reset
