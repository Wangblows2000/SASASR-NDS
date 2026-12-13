#include <nitro/types.h>
typedef struct { u32 a; u32 b; u32 c; u32 d : 24; u32 e : 8; } UnkStruct_020d72a0;
#pragma thumb on
void func_020d72a0(UnkStruct_020d72a0 *p) {
    p->b = 0;
    p->a = 0;
    p->c = 0;
    p->d = 0;
    p->e = 0;
}
#pragma thumb reset
