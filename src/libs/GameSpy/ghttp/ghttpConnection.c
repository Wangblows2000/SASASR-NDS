#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpConnection.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/ghttp/ghttpCommon.h"
#include "libs/GameSpy/ghttp/ghttpProcess.h"
#include "libs/GameSpy/ghttp/types.h"
#include "libs/MSL/common/string.h"

typedef struct W34GReqTab_ghiCleanupConnections W34GReqTab_ghiCleanupConnections;
typedef struct W34GReqTab_ghiEnumConnections W34GReqTab_ghiEnumConnections;
typedef struct W34GReqTab_ghiRequestToConnection W34GReqTab_ghiRequestToConnection;

struct W34GReqTab_ghiCleanupConnections {
    s32 count;          /* 0x00 */
    s32 active;         /* 0x04 */
    s32 unk8;           /* 0x08 */
    GHIConnection **reqs;     /* 0x0c */
};

struct W34GReqTab_ghiEnumConnections {
    s32 count;          /* 0x00 */
    s32 active;         /* 0x04 */
    s32 unk8;           /* 0x08 */
    W34GReq **reqs;     /* 0x0c */
};

struct W34GReqTab_ghiRequestToConnection {
    s32 count;          /* 0x00 */
    s32 active;         /* 0x04 */
    s32 unk8;           /* 0x08 */
    GHIConnection **reqs;     /* 0x0c */
};

/* sGhiConnectionTable: request table */

#pragma thumb on

GHIConnection *ghiRequestToConnection(s32 id) {
    GHIConnection *r;
    ghiLock();
    if (id < 0 || id >= (*(W34GReqTab_ghiRequestToConnection *)&sGhiConnectionTable).count) {
        ghiUnlock();
        return 0;
    }
    r = (*(W34GReqTab_ghiRequestToConnection *)&sGhiConnectionTable).reqs[id];
    if (r->inUse == 0) {
        r = 0;
    }
    ghiUnlock();
    return r;
}

#pragma thumb reset

/* sGhiConnectionTable: request table */

#pragma thumb on

void ghiEnumConnections(void (*fn)(W34GReq *r)) {
    s32 i;
    if ((*(W34GReqTab_ghiEnumConnections *)&sGhiConnectionTable).active <= 0) {
        return;
    }
    ghiLock();
    for (i = 0; i < (*(W34GReqTab_ghiEnumConnections *)&sGhiConnectionTable).count; i++) {
        if ((*(W34GReqTab_ghiEnumConnections *)&sGhiConnectionTable).reqs[i]->inUse != 0) {
            fn((*(W34GReqTab_ghiEnumConnections *)&sGhiConnectionTable).reqs[i]);
        }
    }
    ghiUnlock();
}

#pragma thumb reset

/* sGhiConnectionTable: request table */

#pragma thumb on

void ghiRedirectConnection(GHIConnection *c) {
    gsDebugFormat(8, 3, 0x10, data_0210f740);
    c->state = 0;
    if (c->handle != NULL) {
        gsDebugFormat(8, 3, 0x10, data_0210f758);
        ((void (*)(void *))gsiCancelResolvingThread)(c->handle);
        gsifree((s32)c->handle);
        c->handle = NULL;
    }
    gsifree((s32)c->URL);
    c->URL = c->redirectURL;
    c->redirectURL = NULL;
    gsifree((s32)c->serverAddress);
    c->serverAddress = NULL;
    c->serverIP = 0;
    c->serverPort = 0;
    gsifree((s32)c->requestPath);
    c->requestPath = NULL;
    ((void (*)(s32, s32))shutdown)(c->socket, 2);
    ((void (*)(s32))closesocket)(c->socket);
    c->socket = -1;
    ghiResetBuffer(&c->sendBuffer);
    ghiResetBuffer(&c->encodeBuffer);
    ghiResetBuffer(&c->recvBuffer);
    ghiResetBuffer(&c->decodeBuffer);
    c->statusMajorVersion = 0;
    c->statusMinorVersion = 0;
    c->statusCode = 0;
    c->statusStringIndex = 0;
    c->headerStringIndex = 0;
    c->connectionClosed = 0;
    if (c->encryptor.initialized != 0) {
        if (c->encryptor.cleanupFunc != NULL) {
            c->encryptor.cleanupFunc(c, (GHIEncryptor *)&c->encryptor.interface);
        }
        c->encryptor.initialized = 0;
        if (strncmp(data_0210f780, c->URL, 8) != 0) {
            c->encryptor.engine = 0;
            c->encryptor.interface = 0;
        }
    }
    c->redirectCount++;
}

#pragma thumb reset

/* sGhiConnectionTable: request table */

#pragma thumb on

void ghiCleanupConnections(void) {
    s32 i;
    if ((*(W34GReqTab_ghiCleanupConnections *)&sGhiConnectionTable).reqs != 0) {
        ((void (*)(void (*)(GHIConnection *)))ghiEnumConnections)(((void (*)(GHIConnection *))ghiFreeConnection));
        for (i = 0; i < (*(W34GReqTab_ghiCleanupConnections *)&sGhiConnectionTable).count; i++) {
            gsifree((s32)(*(W34GReqTab_ghiCleanupConnections *)&sGhiConnectionTable).reqs[i]);
        }
        gsifree((s32)(*(W34GReqTab_ghiCleanupConnections *)&sGhiConnectionTable).reqs);
        (*(W34GReqTab_ghiCleanupConnections *)&sGhiConnectionTable).reqs = 0;
        (*(W34GReqTab_ghiCleanupConnections *)&sGhiConnectionTable).count = 0;
        (*(W34GReqTab_ghiCleanupConnections *)&sGhiConnectionTable).active = 0;
    }
}

#pragma thumb reset

