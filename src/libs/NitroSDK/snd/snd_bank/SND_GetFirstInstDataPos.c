#include <nitro/types.h>

typedef struct {
    u32 a;
    u32 b;
} W187Pair;

#pragma thumb on
void SND_GetFirstInstDataPos(W187Pair *p) {
    W187Pair z;
    z.a = 0;
    z.b = 0;
    *p = z;
}
#pragma thumb reset
