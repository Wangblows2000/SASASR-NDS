// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

struct UnkMgr_02064a0c {
    u8 pad0[0x3c];
    u32 f3c;
};

extern "C" BOOL func_02064d10(UnkMgr_02064a0c *, u32);
extern "C" W20Scene *func_02064f04(UnkMgr_02064a0c *, const u32 *);
extern "C" void func_02064650(W20Scene *, s32);
extern "C" void func_02064720(W20Scene *, s32);

extern "C" BOOL func_02064a0c(UnkMgr_02064a0c *p, u32 key, s32 a, s32 b) {
    W20Scene *s;
    if (func_02064d10(p, key)) {
        return TRUE;
    }
    s = func_02064f04(p, &key);
    if (s != 0) {
        func_02064650(s, b);
        func_02064720(s, a);
        p->f3c = 0;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
