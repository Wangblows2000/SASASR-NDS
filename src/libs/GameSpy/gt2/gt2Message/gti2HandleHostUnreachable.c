#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct UnkStruct_020ae394 UnkStruct_020ae394;

UnkStruct_020ae394 *gti2SocketFindConnection(W37Ctx *, u32, u16);
BOOL gti2DumpCallback(W37Ctx *, UnkStruct_020ae394 *, u32, u16, s32, u8 *, s32, s32);
BOOL gti2ConnectionError(UnkStruct_020ae394 *, s32, s32);

BOOL gti2HandleHostUnreachable(W37Ctx *c, u32 ip, u16 port, s32 flag) {
    UnkStruct_020ae394 *conn = gti2SocketFindConnection(c, ip, port);
    if (c->cb2c != NULL) {
        if (!gti2DumpCallback(c, conn, ip, port, 1, NULL, 0, flag)) return FALSE;
    }
    if (conn == NULL) return TRUE;
    return gti2ConnectionError(conn, 6, 1) ? TRUE : FALSE;
}

#pragma thumb reset
