#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 table; } UnkStruct_020af11c;

s32 func_0209c198(void);
void func_020af0e4(void);
void *func_0209b2a0(s32, void (*)(void), void *);

BOOL func_020af11c(UnkStruct_020af11c *c) {
    s32 now = func_0209c198();
    if (func_0209b2a0(c->table, func_020af0e4, &now) == NULL) return TRUE;
    return FALSE;
}

#pragma thumb reset
