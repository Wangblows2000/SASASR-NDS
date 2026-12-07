// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/snd59.h"

#pragma thumb on

extern "C" {
void func_020c677c(SndHandle_w17 *s, s32 vol);

void func_02059b98(UnkObj59_w17 *o, u16 vol) {
    if (SndHandle_w17_IsActive(&o->snd)) {
        o->snd.vol = vol;
        if (*(volatile u16 *)&o->snd.vol > 100) {
            o->snd.vol = 100;
        }
        if (o->v1d()) {
            func_020c677c(&o->snd, 0);
            return;
        }
        func_020c677c(&o->snd, o->snd.vol * o->f93 / 100);
    }
}
}

#pragma thumb reset
