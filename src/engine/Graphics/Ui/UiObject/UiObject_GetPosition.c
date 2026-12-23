// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkSub_02063b9c {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
};

extern "C" void UiObject_GetPosition(W20Obj *p, s32 *out) {
    if (p->fd8 != 0) {
        UnkSub_02063b9c *s = (UnkSub_02063b9c *)((u8 *)p->fd8 + 0x124);
        out[0] = s->f24 + p->f3c;
        out[1] = s->f28 + p->f40;
    } else {
        out[0] = p->f3c;
        out[1] = p->f40;
    }
}

#pragma thumb reset
