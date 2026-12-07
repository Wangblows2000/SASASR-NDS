// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/snd59.h"

#pragma thumb on

extern "C" {
void func_020c677c(SndHandle_w17 *s, s32 vol);
void func_020c67c4(SndHandle_w17 *s, s32 a);

void func_02059c20(UnkObj59_w17 *o, BOOL on) {
    if (SndHandle_w17_IsActive(&o->snd)) {
        if (!o->v1d() && on) {
            func_020c677c(&o->snd, 0);
            func_020c67c4(&o->snd, 1);
            o->snd.f21a = 1;
            return;
        }
        if (o->v1d() && !on) {
            func_020c677c(&o->snd, o->snd.vol);
            func_020c67c4(&o->snd, 0x100);
            o->snd.f21a = 0;
        }
    }
}
}

#pragma thumb reset
