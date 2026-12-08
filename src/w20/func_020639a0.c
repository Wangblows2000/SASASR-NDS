// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkStruct_020627c8 {
    u32 f0;
    s32 f4;
};
extern "C" UnkStruct_020627c8 *func_020627c8(void *, s32);
extern "C" void func_02062c40(void *, s32, s32, u32, u8);

extern "C" BOOL func_020639a0(W20Obj *p, s32 a, s32 b) {
    UnkStruct_020627c8 *r = func_020627c8(p->fd4, b);
    if (r == 0) {
        return FALSE;
    }
    func_02062c40(p->fd4, a, r->f4, p->f58, p->fcf);
    p->fcc = p->f4e;
    p->v45();
    return TRUE;
}

#pragma thumb reset
