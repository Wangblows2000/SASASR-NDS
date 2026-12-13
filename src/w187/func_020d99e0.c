#include <nitro/types.h>

typedef struct {
    u32 a;
    u32 b;
} W187Pair;

#pragma thumb on
void func_020d99e0(W187Pair *p) {
    W187Pair z;
    z.a = 0;
    z.b = 0;
    *p = z;
}
#pragma thumb reset
