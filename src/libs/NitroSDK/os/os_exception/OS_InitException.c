#include <nitro/types.h>

typedef struct { u32 debuggerHandler; u32 f4; u32 userHandler; } UnkStruct_021299a8;
extern UnkStruct_021299a8 OSi_DebuggerHandler;
void OSi_ExceptionHandler(void);

#define EXCP_VECTOR ((u32 *)0x02fffd9c)

#pragma thumb on

void OS_InitException(void) {
    u32 v = *EXCP_VECTOR;
    if (v < 0x02600000 || v >= 0x02800000) {
        v = 0;
    }
    OSi_DebuggerHandler.debuggerHandler = v;
    if (!v) {
        u32 *vec = EXCP_VECTOR;
        *vec = (u32)OSi_ExceptionHandler;
        vec = (u32 *)((u32)vec & 0xff7fffff);
        *vec = (u32)OSi_ExceptionHandler;
    }
    OSi_DebuggerHandler.userHandler = 0;
}

#pragma thumb reset
