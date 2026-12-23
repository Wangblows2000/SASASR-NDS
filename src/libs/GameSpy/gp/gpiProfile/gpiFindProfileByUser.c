#include <nitro/types.h>
#include "w36/ctx.h"

#pragma thumb on

typedef struct {
    s32 a;
    s32 b;
    void **out;
    s32 found;
} Find_020a9e44;

s32 gpiCheckProfileForUser(void *a, void *b);
BOOL gpiProfileMap(W36Obj *o, void *cb, void *arg);

s32 gpiFindProfileByUser(W36Obj *o, s32 a, s32 b, void **out) {
    Find_020a9e44 f;
    f.a = a;
    f.b = b;
    f.found = 0;
    f.out = out;
    gpiProfileMap(o, gpiCheckProfileForUser, &f);
    if (f.found == 0) {
        *out = 0;
    }
    return 0;
}

#pragma thumb reset
