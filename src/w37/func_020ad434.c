#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; } UnkStruct_020ad434;

void func_020ad468(UnkStruct_020ad434 *);
void func_020aeaf4(UnkStruct_020ad434 *);
void func_020acf20(UnkStruct_020ad434 *, s32);
void func_020aef28(UnkStruct_020ad434 *);
void func_020ae830(UnkStruct_020ad434 *);

void func_020ad434(UnkStruct_020ad434 *o, BOOL now) {
    if (now) {
        if (o->state < 7) {
            func_020ad468(o);
            func_020aeaf4(o);
            func_020acf20(o, 0);
            func_020aef28(o);
        }
    } else {
        o->state = 6;
        func_020ae830(o);
    }
}

#pragma thumb reset
