#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020af148_conn UnkStruct_020af148_conn;
typedef struct { u8 pad0[0x10]; s32 list; } UnkStruct_020af148;

s32 func_0209ae5c(s32);
UnkStruct_020af148_conn **func_0209ae60(s32, s32);
void func_020aef28(UnkStruct_020af148_conn *);

void func_020af148(UnkStruct_020af148 *c) {
    s32 i;
    for (i = func_0209ae5c(c->list) - 1; i >= 0; i--) {
        func_020aef28(*func_0209ae60(c->list, i));
    }
}

#pragma thumb reset
