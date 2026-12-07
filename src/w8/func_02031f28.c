#include <nitro/types.h>

typedef struct {
    u8 pad0[0xacc];
    u8 facc;
} UnkRacer_02031f28;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_02031f28;

extern UnkRacer_02031f28 *data_027e0074[];

void func_020297c0(UnkRacer_02031f28 *);
BOOL func_0202c57c(UnkRacer_02031f28 *);

#pragma thumb on
s32 func_02031f28(UnkStruct_02031f28 *o)
{
    s32 n = 0;
    s32 i;
    UnkRacer_02031f28 *r;
    for (i = 0; i < o->f774; i++) {
        r = data_027e0074[i];
        func_020297c0(r);
        if (r->facc == 0 && !func_0202c57c(r)) {
            n++;
        }
    }
    return n;
}
#pragma thumb reset
