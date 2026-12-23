#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 a;
    u16 b;
} UnkStruct_020aebdc;

s32 gti2ConnectionCompare(UnkStruct_020aebdc **pa, UnkStruct_020aebdc **pb) {
    UnkStruct_020aebdc *a = *pa;
    UnkStruct_020aebdc *b = *pb;
    if (a->a != b->a) {
        return a->a - b->a;
    }
    return (s16)(a->b - b->b);
}

#pragma thumb reset
