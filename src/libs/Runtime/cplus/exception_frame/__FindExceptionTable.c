#include <nitro/types.h>

typedef struct ExceptionTableInfo {
    u8 unk0[0xc];
    void *start;
    void *end;
} ExceptionTableInfo;

extern char __exception_table_start__[];
extern char __exception_table_end__[];

#pragma thumb on

BOOL __FindExceptionTable(ExceptionTableInfo *info, u32 pc) {
    info->start = __exception_table_start__;
    info->end = __exception_table_end__;
    return TRUE;
}

#pragma thumb reset
