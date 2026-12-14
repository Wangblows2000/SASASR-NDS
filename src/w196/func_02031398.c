#include <nitro/types.h>

typedef struct UnkObj60_02031398 {
    void (**vt)(struct UnkObj60_02031398 *);
} UnkObj60_02031398;

typedef struct {
    u8 pad0[0xacc];
    u8 facc;
} UnkRacer_02031398;

typedef struct {
    u8 pad0[0x60];
    UnkObj60_02031398 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x7c4 - 0x778];
    u32 f7c4;
    u8 pad7c8[4];
    u32 f7cc;
} UnkStruct_02031398;

extern UnkRacer_02031398 *data_027e0074[];
extern u32 data_02114ec0;

void func_0205e214(u32 id, s32 *p);
void func_0205e0b4(u32 id, s32 a);

#pragma thumb on

static inline void SetPitch_02031398(u32 id, s32 p)
{
    s32 a = p;
    func_0205e214(id, &a);
}

void func_02031398(UnkStruct_02031398 *o)
{
    u32 now;
    BOOL play;
    u32 sec;
    s32 n = 0;
    u32 rem;
    s32 pitch;
    s32 i;

    for (i = 0; i < o->f774; i++) {
        if (data_027e0074[i]->facc == 0) {
            n++;
        }
    }
    if (n == 0 || o->f7c4 == 0) {
        return;
    }
    now = *(vu32 *)0x02fffc3c;
    if (o->f7cc == 0) {
        o->f7cc = now + o->f7c4;
        data_02114ec0 = 1000;
    }
    if (o->f7cc <= now) {
        o->f7c4 = 0;
        o->f60->vt[8](o->f60);
    } else {
        o->f7c4 = o->f7cc - now;
    }
    rem = o->f7c4;
    play = FALSE;
    pitch = 0x1000;
    sec = (rem + 14) / 15;
    if (rem <= 600) {
        if (rem > 300) {
            if (sec != data_02114ec0 && (sec & 3) == 0) {
                play = TRUE;
            }
        } else if (rem > 150) {
            if (sec != data_02114ec0 && (sec & 1) == 0) {
                play = TRUE;
                pitch = 0x119a;
            }
        } else {
            if (sec != data_02114ec0) {
                play = TRUE;
                pitch = 0x1333;
            }
        }
    }
    if (play) {
        SetPitch_02031398(0x154b07a0, pitch);
        func_0205e0b4(0x154b07a0, 0);
        data_02114ec0 = sec;
    }
}

#pragma thumb reset
