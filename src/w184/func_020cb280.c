#include <nitro/types.h>
typedef struct { u32 a0, a4, a8, ac, b0, b4, b8, bc; } UnkStruct_020cb280;
#pragma thumb on
void func_020cb280(UnkStruct_020cb280 *o) {
    o->a8 = 0;
    o->a4 = 0;
    o->a0 = 0;
    o->bc = 0;
    o->b8 = 0;
    o->ac = 0;
    o->ac |= 0x2300;
    o->b0 = 0;
    o->b4 = 0;
}
#pragma thumb reset
