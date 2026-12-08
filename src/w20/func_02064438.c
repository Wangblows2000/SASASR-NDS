// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void func_02062b60(void *, void *, void *, s32, u32, u8);

extern "C" void func_02064438(W20Obj *p) {
    func_02062b60(p->fd4, p->f30, (u8 *)p + 0x11c, p->f68, p->f58, p->fcf);
    p->fcc = p->f4e;
    p->v45();
}

#pragma thumb reset
