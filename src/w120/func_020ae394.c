#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct UnkStruct_020ae394 UnkStruct_020ae394;

UnkStruct_020ae394 *func_020aec04(W37Ctx *, u32, u16);
BOOL func_020ad0c0(W37Ctx *, UnkStruct_020ae394 *, u32, u16, s32, u8 *, s32, s32);
BOOL func_020ad7a8(UnkStruct_020ae394 *, s32, s32);

BOOL func_020ae394(W37Ctx *c, u32 ip, u16 port, s32 flag) {
    UnkStruct_020ae394 *conn = func_020aec04(c, ip, port);
    if (c->cb2c != NULL) {
        if (!func_020ad0c0(c, conn, ip, port, 1, NULL, 0, flag)) return FALSE;
    }
    if (conn == NULL) return TRUE;
    return func_020ad7a8(conn, 6, 1) ? TRUE : FALSE;
}

#pragma thumb reset
