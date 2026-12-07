// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/bits3c.h>
extern "C" void func_0202b428(u8 *, s32, s32);
extern "C" void func_0202677c(u8 *, s32);
#pragma thumb on
static inline bool get(UnkStruct_Bits3c *p) { return p->b14 != 0; }
extern "C" void func_02023df0(void *p0, UnkStruct_Bits3c *p1, u8 *e) {
    if (e[0xacc] == 0 && p1->b0) {
        func_0202b428(e, p1->b1 ? 0 : 1, 1);
    }
    *(u32 *)(e + 0xac0) = p1->c;
    if (get(p1)) {
        func_0202677c(e, 0);
    }
}
#pragma thumb reset
