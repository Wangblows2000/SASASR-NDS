#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; void *f4; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
extern u8 data_02122210[];
s32 func_020ba56c(u32 ip);
u8 *func_020b93e0(u32 ip);
void func_020b974c(u8 *e);
void func_020b9d30(s32 a, s32 b, W41Pcb *c, s32 flags);

void func_020ba580(W41Pcb *c, s32 flags) {
    if (func_020ba56c(c->ip) != 0 || data_02129724.f4 != data_02122210) {
        func_020b9d30(0, 0, c, flags);
    } else {
        func_020b974c(func_020b93e0(c->ip));
    }
}

#pragma thumb reset
