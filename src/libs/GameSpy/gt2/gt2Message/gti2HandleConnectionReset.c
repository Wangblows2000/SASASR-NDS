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

UnkStruct_020ae304 *gti2SocketFindConnection(W37Ctx *, s32, s32);
BOOL gti2DumpCallback(W37Ctx *, UnkStruct_020ae304 *, s32, s32, s32, s32, s32, s32);
u32 current_time(void);
BOOL gti2ConnectionError(UnkStruct_020ae304 *, s32, s32);

BOOL gti2HandleConnectionReset(W37Ctx *c, s32 a1, s32 a2) {
    UnkStruct_020ae304 *conn = gti2SocketFindConnection(c, a1, a2);
    if (c->cb2c != NULL) {
        if (!gti2DumpCallback(c, conn, a1, a2, 1, 0, 0, 0)) return FALSE;
    }
    if (conn == NULL) return TRUE;
    if (conn->state == 0) {
        if (conn->timeout == 0 || current_time() - conn->start < conn->timeout) return TRUE;
        if (!gti2ConnectionError(conn, 6, 1)) return FALSE;
    } else {
        if (!gti2ConnectionError(conn, 2, 1)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
