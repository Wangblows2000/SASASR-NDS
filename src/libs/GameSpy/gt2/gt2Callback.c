#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Callback.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/GameSpy/gt2/gt2Socket.h"

typedef struct CbHolder_020acfc0 CbHolder_020acfc0;
typedef struct CbHolder_020ad040 CbHolder_020ad040;

typedef void (*CbFn_020ad0c0)(GTI2Socket *, GTI2Connection *, s32, s32, s32, s32, s32);

typedef void (*CbFn_020ad040)(UnkStruct_020ad040 *, s32, s32, s32, s32);

struct CbHolder_020ad040 { CbFn_020ad040 fn; };

typedef void (*CbFn_020acfc0)(UnkStruct_020acfc0 *, s32, s32, s32, s32);

struct CbHolder_020acfc0 { CbFn_020acfc0 fn; };

typedef float (*CbFn_020ad14c)(GTI2Socket *, s32, s32, s32, s32);

#pragma thumb on

BOOL gti2SocketErrorCallback(GTI2Socket *o) {
    if (o == 0) {
        return TRUE;
    }
    if (o->socketErrorCallback == 0) {
        return TRUE;
    }
    o->callbackLevel++;
    o->socketErrorCallback(o);
    o->callbackLevel--;
    if (o->close != 0 && o->callbackLevel == 0) {
        gti2CloseSocket((u8 *)o);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2ConnectAttemptCallback(W36HtConn *o, GTI2Connection *r, s32 a2, s32 a3, s32 x, s32 y, s32 z) {
    if (o == 0 || r == 0) {
        return TRUE;
    }
    if (o->onData == 0) {
        return TRUE;
    }
    if (z == 0 || y == 0) {
        y = 0;
        z = 0;
    }
    o->busy++;
    r->callbackLevel++;
    o->onData(o, r, a2, a3, x, y, z);
    o->busy--;
    r->callbackLevel--;
    if (o->pendingFree != 0 && o->busy == 0) {
        gti2CloseSocket((u8 *)o);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2ConnectedCallback(W36HtReq *r, s32 a1, s32 a2, s32 a3) {
    if (r == 0) {
        return TRUE;
    }
    r->state = a1;
    if (r->cb == 0) {
        return TRUE;
    }
    if (a3 == 0 || a2 == 0) {
        a2 = 0;
        a3 = 0;
    }
    r->busy++;
    r->conn->callbackLevel++;
    r->cb(r, a1, a2, a3);
    r->busy--;
    r->conn->callbackLevel--;
    if (r->conn->close != 0 && r->conn->callbackLevel == 0) {
        gti2CloseSocket((u8 *)r->conn);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2ReceivedCallback(W36HtReq *r, s32 a1, s32 a2, s32 a3) {
    if (r == 0) {
        return TRUE;
    }
    if (r->cb2 == 0) {
        return TRUE;
    }
    if (a2 == 0 || a1 == 0) {
        a1 = 0;
        a2 = 0;
    }
    r->busy++;
    r->conn->callbackLevel++;
    r->cb2(r, a1, a2, a3);
    r->busy--;
    r->conn->callbackLevel--;
    if (r->conn->close != 0 && r->conn->callbackLevel == 0) {
        gti2CloseSocket((u8 *)r->conn);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2ClosedCallback(W36HtReq *r, s32 a1) {
    if (r == 0) {
        return TRUE;
    }
    if (r->cb3 == 0) {
        return TRUE;
    }
    r->busy++;
    r->conn->callbackLevel++;
    r->cb3(r, a1);
    r->busy--;
    r->conn->callbackLevel--;
    if (r->conn->close != 0 && r->conn->callbackLevel == 0) {
        gti2CloseSocket((u8 *)r->conn);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2PingCallback(W36HtReq *r, s32 a1) {
    if (r == 0) {
        return TRUE;
    }
    if (r->cb4 == 0) {
        return TRUE;
    }
    r->busy++;
    r->conn->callbackLevel++;
    r->cb4(r, a1);
    r->busy--;
    r->conn->callbackLevel--;
    if (r->conn->close != 0 && r->conn->callbackLevel == 0) {
        gti2CloseSocket((u8 *)r->conn);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2SendFilterCallback(UnkStruct_020acfc0 *o, s32 a1, s32 a2, s32 a3, s32 a4) {
    CbHolder_020acfc0 *h;
    GTI2Socket *c;
    if (o == NULL) return TRUE;
    h = ((CbHolder_020acfc0 * (*)(s32))ArrayNth)(o->handler);
    if (h == NULL) return TRUE;
    if (a3 == 0 || a2 == 0) {
        a2 = 0;
        a3 = 0;
    }
    o->depth++;
    o->ctx->callbackLevel++;
    h->fn(o, a1, a2, a3, a4);
    o->depth--;
    o->ctx->callbackLevel--;
    c = o->ctx;
    if (c->close != 0 && c->callbackLevel == 0) {
        gti2CloseSocket((u8 *)c);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2ReceiveFilterCallback(UnkStruct_020ad040 *o, s32 a1, s32 a2, s32 a3, s32 a4) {
    CbHolder_020ad040 *h;
    GTI2Socket *c;
    if (o == NULL) return TRUE;
    h = ((CbHolder_020ad040 * (*)(s32))ArrayNth)(o->handler);
    if (h == NULL) return TRUE;
    if (a3 == 0 || a2 == 0) {
        a2 = 0;
        a3 = 0;
    }
    o->depth++;
    o->ctx->callbackLevel++;
    h->fn(o, a1, a2, a3, a4);
    o->depth--;
    o->ctx->callbackLevel--;
    c = o->ctx;
    if (c->close != 0 && c->callbackLevel == 0) {
        gti2CloseSocket((u8 *)c);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2DumpCallback(GTI2Socket *c, GTI2Connection *o, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    CbFn_020ad0c0 fn;
    if (c == NULL) return TRUE;
    if (a7 != 0) {
        fn = (CbFn_020ad0c0)c->sendDumpCallback;
    } else {
        fn = (CbFn_020ad0c0)c->receiveDumpCallback;
    }
    if (fn == NULL) return TRUE;
    if (a6 == 0 || a5 == 0) {
        a5 = 0;
        a6 = 0;
    }
    c->callbackLevel++;
    if (o != NULL) o->callbackLevel++;
    fn(c, o, a2, a3, a4, a5, a6);
    c->callbackLevel--;
    if (o != NULL) o->callbackLevel--;
    if (c->close != 0 && c->callbackLevel == 0) {
        gti2CloseSocket((u8 *)c);
        return FALSE;
    }
    return TRUE;
}

BOOL gti2UnrecognizedMessageCallback(GTI2Socket *c, s32 a1, s32 a2, s32 a3, s32 a4, float *out) {
    s32 d;
    *out = 0.0f;
    if (c == NULL) return TRUE;
    if (c->unrecognizedMessageCallback == NULL) return TRUE;
    if (a4 == 0 || a3 == 0) {
        a3 = 0;
        a4 = 0;
    }
    c->callbackLevel++;
    *out = ((CbFn_020ad14c)c->unrecognizedMessageCallback)(c, a1, a2, a3, a4);
    d = c->callbackLevel - 1;
    c->callbackLevel = d;
    if (c->close != 0 && d == 0) {
        gti2CloseSocket((u8 *)c);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

