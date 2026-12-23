#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpMain.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/ghttp/ghttpCallbacks.h"
#include "libs/GameSpy/ghttp/ghttpCommon.h"
#include "libs/GameSpy/ghttp/ghttpConnection.h"
#include "libs/GameSpy/ghttp/ghttpPost.h"
#include "libs/GameSpy/ghttp/ghttpProcess.h"

#pragma thumb on

void ghiHandleStatus(GHIConnection *c) {
    s32 code = c->statusCode;
    switch (code / 100) {
    case 1:
    case 2:
    case 3:
        return;
    case 4:
        switch (code) {
        case 401:
            c->result = 9;
            return;
        case 403:
            c->result = 10;
            return;
        case 404:
        case 410:
            c->result = 11;
            return;
        case 402:
        case 405:
        case 406:
        case 407:
        case 408:
        case 409:
        default:
            c->result = 8;
            return;
        }
    case 5:
        c->result = 12;
        break;
    }
}

s32 ghiProcessConnection(GHIConnection *c) {
    s32 done;
    if (c->processing != 0) {
        return 0;
    }
    c->processing = 1;
    if (c->state == 0) {
        ghiDoSocketInit(c);
    }
    if (c->state == 1) {
        ghiDoHostLookup(c);
    }
    if (c->state == 2) {
        ghiDoLookupPending(c);
    }
    if (c->state == 3) {
        ghiDoConnecting(c);
    }
    if (c->state == 4) {
        ghiDoSecuringSession(c);
    }
    if (c->state == 5) {
        ghiDoSendingRequest(c);
    }
    if (c->state == 6) {
        ghiDoPosting(c);
    }
    if (c->state == 7) {
        ghiDoWaiting(c);
    }
    if (c->state == 8) {
        ghiDoReceivingStatus(c);
    }
    if (c->state == 9) {
        ghiDoReceivingHeaders(c);
    }
    if (c->state == 10) {
        ghiDoReceivingFile(c);
    }
    if (c->redirectURL != NULL) {
        ghiRedirectConnection(c);
    }
    done = c->completed;
    if (c->result == 0x12 && done == 0 && !CanReceiveOnSocket(c->socket)) {
        c->completed = 1;
    }
    if (c->completed != 0) {
        ghiHandleStatus(c);
        ghiCallCompletedCallback((W34GConn *)c);
        ghiFreeConnection(c);
    } else {
        c->processing = 0;
    }
    return done;
}

void ghttpStartup(void) {
    ghiLock();
    s32 t0 = (*(u32 *)ghiReferenceCount + 0x1);
    *(u32 *)ghiReferenceCount = t0;
    if (t0 == 1) {
        ((s32 (*)())ghiCreateLock)(ghiReferenceCount, t0);
        *(u32 *)((u8 *)&ghiThrottleBufferSize) = 0x7d;
        *(u32 *)ghiThrottleTimeDelay = 0xfa;
        return;
    }
    ((s32 (*)())ghiUnlock)(ghiReferenceCount, t0);
}

void ghttpCleanup(void) {
    ghiLock();
    s32 t0 = (*(u32 *)ghiReferenceCount - 0x1);
    *(u32 *)ghiReferenceCount = t0;
    if (t0 == 0) {
        ((s32 (*)())ghiCleanupConnections)(ghiReferenceCount, t0);
        s32 t1 = *(u32 *)((u8 *)&ghiProxyAddress);
        s32 v2 = t1;
        if (t1 != 0) {
            gsifree(v2);
            *(u32 *)((u8 *)&ghiProxyAddress) = 0;
            v2 = 0;
        }
        ((s32 (*)())ghiUnlock)(v2);
        ghiFreeLock();
        return;
    }
    ((s32 (*)())ghiUnlock)();
}

s32 ghttpGetExA(const char *url, const char *headers, const void *post, s32 postLen, void *a4, void *a5,
                  s32 blocking, void *a7, void *a8, void *a9) {
    GHIConnection *c;
    BOOL ok;
    if (url == NULL || url[0] == 0) {
        return -1;
    }
    if (postLen < 0) {
        return -1;
    }
    if (post != NULL && postLen == 0) {
        return -1;
    }
    if ((*(s32 *)ghiReferenceCount) == 0) {
        ghttpStartup();
    }
    c = ghiNewConnection();
    if (c == NULL) {
        return -1;
    }
    c->type = 0;
    c->URL = (char *)goastrdup((s32)url);
    if (c->URL == NULL) {
        ghiFreeConnection(c);
        return -1;
    }
    if (headers != NULL && headers[0] != 0) {
        c->sendHeaders = (char *)goastrdup((s32)headers);
        if (c->sendHeaders == NULL) {
            ghiFreeConnection(c);
            return -1;
        }
    }
    c->post = a4;
    c->blocking = blocking;
    c->progressCallback = a7;
    c->completedCallback = a8;
    c->callbackParam = a9;
    c->throttle = (GHTTPBool)a5;
    c->userBufferSupplied = post != NULL ? TRUE : FALSE;
    if (c->userBufferSupplied) {
        ok = ghiInitFixedBuffer((s32)c, (u8 *)&c->getFileBuffer, post, postLen);
    } else {
        ok = ghiInitBuffer((s32)c, (u8 *)&c->getFileBuffer, 0x800, 0x800);
    }
    if (!ok) {
        ghiFreeConnection(c);
        return -1;
    }
    if (a4 != NULL && !ghiPostInitState((UnkStruct_020a12b4 *)c)) {
        ghiFreeConnection(c);
        return -1;
    }
    if (blocking) {
        while (!ghiProcessConnection(c)) {
            ((void (*)(s32))msleep)(10);
        }
        return 0;
    }
    return c->request;
}

void ghttpThink(void) {
    ghiEnumConnections((u32)ghiProcessConnection);
}

void ghttpCancelRequest(void) {
    s32 t0 = ((s32 (*)())ghiRequestToConnection)();
    if (t0 != 0) {
        ((s32 (*)())ghiFreeConnection)();
    }
}

#pragma thumb reset

