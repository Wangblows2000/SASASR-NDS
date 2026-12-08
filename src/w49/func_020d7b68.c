#include <nitro/types.h>

typedef struct { u32 debuggerHandler; u32 f4; u32 userHandler; } UnkStruct_021299a8;
extern UnkStruct_021299a8 data_021299a8;
void func_020d7bac(void);

#define EXCP_VECTOR ((u32 *)0x02fffd9c)

#pragma thumb on

void func_020d7b68(void) {
    u32 v = *EXCP_VECTOR;
    if (v < 0x02600000 || v >= 0x02800000) {
        v = 0;
    }
    data_021299a8.debuggerHandler = v;
    if (!v) {
        u32 *vec = EXCP_VECTOR;
        *vec = (u32)func_020d7bac;
        vec = (u32 *)((u32)vec & 0xff7fffff);
        *vec = (u32)func_020d7bac;
    }
    data_021299a8.userHandler = 0;
}

#pragma thumb reset
