// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVec {
    s32 x, y, z;
    UnkVec() {}
    UnkVec(s32 ax, s32 ay, s32 az) { x = ax; y = ay; z = az; }
    UnkVec &operator=(const UnkVec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
static inline UnkVec operator-(const UnkVec &a, const UnkVec &b) { return UnkVec(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline UnkVec operator+(const UnkVec &a, const UnkVec &b) { return UnkVec(a.x + b.x, a.y + b.y, a.z + b.z); }
struct UnkStruct_02028bfc { u8 pad0[4]; UnkVec pos; u8 pad10[0xad0 - 0x10]; s32 fad0; UnkVec fad4; };
#pragma thumb on
extern "C" void func_02028bfc(UnkStruct_02028bfc *p, UnkVec *a, UnkVec *b) {
    if (p->fad0 == 0) {
        p->fad0 = 1;
        UnkVec d = p->pos - *a;
        p->fad4 = *b + d;
    }
}
#pragma thumb reset
