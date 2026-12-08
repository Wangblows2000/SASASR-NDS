#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    s32 state;
    u8 pad10[0x1c - 0x10];
    u32 start;    /* 0x1c */
    u32 timeout;  /* 0x20 */
} UnkStruct_020ae304;

UnkStruct_020ae304 *func_020aec04(W37Ctx *, s32, s32);
BOOL func_020ad0c0(W37Ctx *, UnkStruct_020ae304 *, s32, s32, s32, s32, s32, s32);
u32 func_0209c198(void);
BOOL func_020ad7a8(UnkStruct_020ae304 *, s32, s32);

BOOL func_020ae304(W37Ctx *c, s32 a1, s32 a2) {
    UnkStruct_020ae304 *conn = func_020aec04(c, a1, a2);
    if (c->cb2c != NULL) {
        if (!func_020ad0c0(c, conn, a1, a2, 1, 0, 0, 0)) return FALSE;
    }
    if (conn == NULL) return TRUE;
    if (conn->state == 0) {
        if (conn->timeout == 0 || func_0209c198() - conn->start < conn->timeout) return TRUE;
        if (!func_020ad7a8(conn, 6, 1)) return FALSE;
    } else {
        if (!func_020ad7a8(conn, 2, 1)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
