#include <nitro/types.h>
#include "libs/GameSpy/common/gsUdpEngine.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/GameSpy/types.h"
#include "libs/MSL/common/mem.h"

typedef struct UnkEnt_0209e2d0 UnkEnt_0209e2d0;
typedef struct UnkKey_0209e558 UnkKey_0209e558;
typedef struct UnkKey_0209e930 UnkKey_0209e930;
typedef struct UnkName_0209e558 UnkName_0209e558;
typedef struct UnkName_0209e6d4 UnkName_0209e6d4;
typedef struct UnkName_0209e930 UnkName_0209e930;

struct UnkEnt_0209e2d0 {
    u32 ip;                 /* 0x00 */
    u16 port;               /* 0x04 */
    void *conn;             /* 0x08 */
    GSUdpMsgName name;  /* 0x0c */
    u8 pad1C[0x48 - 0x1c];
};

typedef void (*UnkCb_0209e2d0)(u32 ip, u16 port, void *arg, const u8 *data, s32 len, void *param);

struct UnkName_0209e930 {
    char c[16];
};

struct UnkKey_0209e930 {
    u8 pad0[0x10];
    UnkName_0209e930 name;
    u8 pad20[0x3c - 0x20];
};

struct UnkName_0209e6d4 {
    char c[16];
};

struct UnkName_0209e558 {
    char c[16];
};

struct UnkKey_0209e558 {
    UnkName_0209e558 name;  /* 0x00 */
    u8 pad10[0x3c - 0x10];
};

typedef void (*UnkCb_0209e180)(u32 ip, u16 port, const u8 *data, s32 len, void *param, void *param2);

#pragma thumb on

s32 gsUdpEngineGetEngine(void) {
    return (s32)sUdpEngine_gsUdpEngine;
}

void gsUdpMsgHandlerFree(u8 *p0) {
    ArrayFree((DArrayImplementation *)*(u32 *)((u8 *)p0 + 0x20));
}

void gsUdpMsgHandlerCompare(s32 p0, s32 p1) {
    memcmp((const void *)p0, (const void *)p1, 0x10);
}

void gsUdpMsgHandlerCompare2(s32 p0, s32 p1) {
    memcmp(((u8 *)p0 + 0x10), ((u8 *)p1 + 0x10), 0x10);
}

s32 gsUdpRemotePeerCompare(u8 *p0, u8 *p1) {
    if (*(u32 *)p0 != *(u32 *)p1) {
        return 1;
    }
    if (*(u16 *)((u8 *)p0 + 0x4) != *(u16 *)((u8 *)p1 + 0x4)) {
        return 1;
    }
    return 0;
}

s32 gsUdpRemotePeerCompare2(u8 *p0, u8 *p1) {
    if (*(u32 *)((u8 *)p0 + 0x8) != *(u32 *)((u8 *)p1 + 0x8)) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

void gsUdpSocketError(void) {
    s32 n;
    s32 i;
    GSUdpEngineObject *nn;
    GSUdpMsgHandler *e;
    nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    gsDebugFormat(10, 0, 0x10, data_0210f1c8);
    if (nn->mAppNetworkError != 0) {
        nn->mAppNetworkError(3, nn->mAppUserData);
    }
    n = ArrayLength((u8 *)nn->mMsgHandlers);
    for (i = 0; i < n; i++) {
        e = (GSUdpMsgHandler *)ArrayNth(nn->mMsgHandlers, i);
        if (e->mNetworkError != 0) {
            e->mNetworkError(3, e->mUserData);
        }
    }
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

void gsUdpClosedRoutingCB(void *conn, s32 reason) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    GSUdpRemotePeer key;
    char buf[24];
    s32 n;
    s32 i;
    GSUdpMsgHandler *e;
    s32 idx;
    if (reason == 2 || reason == 3) {
        reason = 2;
    } else if (reason == 4) {
        reason = 3;
    }
    gsDebugFormat(10, 0, 0x10, data_0210f208, gt2AddressToString(gt2GetRemoteIP(conn), ((u16 (*)(void *))gt2GetRemotePort)(conn), buf));
    i = 0;
    n = ArrayLength((u8 *)nn->mMsgHandlers);
    for (; i < n; i++) {
        e = (GSUdpMsgHandler *)ArrayNth(nn->mMsgHandlers, i);
        if (e->mClosed != NULL) {
            gsDebugFormat(10, 0, 0x10, data_0210f230);
            e->mClosed(gt2GetRemoteIP(conn), ((u16 (*)(void *))gt2GetRemotePort)(conn), reason, e->mUserData);
        }
    }
    if (nn->mAppClosed != NULL) {
        gsDebugFormat(10, 0, 0x10, data_0210f26c);
        ((void (*)(u32, u16, s32, void *))nn->mAppClosed)(gt2GetRemoteIP(conn), ((u16 (*)(void *))gt2GetRemotePort)(conn), reason, nn->mAppUserData);
    }
    key.mConnection = conn;
    idx = ArraySearch(nn->mRemotePeers, &key, ((s32 (*)(const void *, const void *))gsUdpRemotePeerCompare2), 0, 0);
    if (idx != -1) {
        ArrayDeleteAt((s32)nn->mRemotePeers, idx);
    }
}

void gsUdpConnectedRoutingCB(void *addr, u32 reason) {
    char buf[0x18];
    GSUdpRemotePeer key;
    GSUdpRemotePeer key2;
    GSUdpEngineObject *nn;
    s32 n;
    s32 code;
    s32 idx;
    s32 i;
    s32 flag;
    GSUdpMsgHandler *ent;

    nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    switch (reason) {
    case 7:
        code = 7;
        break;
    case 2:
        code = 2;
        break;
    case 6:
        code = 6;
        break;
    case 0:
        code = 0;
        break;
    default:
        code = 0xd;
        break;
    }
    if (reason == 2) {
        key.mAddr = gt2GetRemoteIP(addr);
        key.mPort = ((u16 (*)(void *))gt2GetRemotePort)(addr);
        idx = ArraySearch(nn->mRemotePeers, &key, ((s32 (*)(const void *, const void *))gsUdpRemotePeerCompare), 0, 0);
        if (idx != -1) {
            gsDebugFormat(10, 0, 0x10, data_0210f29c, gt2AddressToString(gt2GetRemoteIP(addr), ((u16 (*)(void *))gt2GetRemotePort)(addr), buf));
            ArrayDeleteAt((s32)nn->mRemotePeers, idx);
        }
    }
    n = ArrayLength((u8 *)nn->mMsgHandlers);
    for (i = 0; i < n; i++) {
        ent = ArrayNth(nn->mMsgHandlers, i);
        key2.mAddr = gt2GetRemoteIP(addr);
        key2.mPort = ((u16 (*)(void *))gt2GetRemotePort)(addr);
        idx = ArraySearch(ent->mPendingConnections, &key2, ((s32 (*)(const void *, const void *))gsUdpRemotePeerCompare), 0, 0);
        if (idx != -1) {
            if (ent->mConnected != NULL) {
                gsDebugFormat(10, 0, 0x10, data_0210f2c4);
                flag = 0;
                if (reason == 2) {
                    flag = 1;
                }
                ent->mConnected(gt2GetRemoteIP(addr), ((u16 (*)(void *))gt2GetRemotePort)(addr), code, flag, ent->mUserData);
            }
            ArrayDeleteAt((s32)ent->mPendingConnections, idx);
            return;
        }
    }
    if (nn->mAppPendingConnections > 0) {
        if (nn->mAppConnected != NULL) {
            gsDebugFormat(10, 0, 0x10, data_0210f2fc);
            flag = 0;
            if (reason == 2) {
                flag = 1;
            }
            nn->mAppConnected(gt2GetRemoteIP(addr), ((u16 (*)(void *))gt2GetRemotePort)(addr), code, flag, nn->mAppUserData);
        }
        nn->mAppPendingConnections--;
    }
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

void gsUdpPingRoutingCB(void *addr, void *data) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    char buf[0x18];
    s32 n;
    s32 i;
    GSUdpMsgHandler *e;
    gsDebugFormat(10, 0, 0x10, data_0210f328, gt2AddressToString(gt2GetRemoteIP(addr), ((u16 (*)(void *))gt2GetRemotePort)(addr), buf));
    n = ArrayLength((u8 *)nn->mMsgHandlers);
    for (i = 0; i < n; i++) {
        e = (GSUdpMsgHandler *)ArrayNth(nn->mMsgHandlers, i);
        if (e->mPingReply != 0) {
            gsDebugFormat(10, 0, 0x10, data_0210f34c);
            e->mPingReply(gt2GetRemoteIP(addr), ((u16 (*)(void *))gt2GetRemotePort)(addr), (u32)data, e->mUserData);
            return;
        }
    }
    if (nn->mAppPingReply != 0) {
        gsDebugFormat(10, 0, 0x10, data_0210f374);
        nn->mAppPingReply(gt2GetRemoteIP(addr), ((u16 (*)(void *))gt2GetRemotePort)(addr), (u32)data, nn->mAppUserData);
    }
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

void gsUdpReceivedRoutingCB(void *conn, const u8 *data, s32 len, void *param) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    GSUdpMsgHandler key;
    char buf[24];
    s32 idx;
    GSUdpMsgHandler *e;
    gsDebugFormat(10, 0, 0x10, data_0210f390, gt2AddressToString(gt2GetRemoteIP(conn), ((u16 (*)(void *))gt2GetRemotePort)(conn), buf));
    if (len >= 16) {
        __memcpy(&key.mHeader, data, 16);
        idx = ArraySearch(nn->mMsgHandlers, &key, ((s32 (*)(const void *, const void *))gsUdpMsgHandlerCompare2), 0, 0);
        if (idx != -1) {
            e = (GSUdpMsgHandler *)ArrayNth(nn->mMsgHandlers, idx);
            if (e->mReceived != NULL) {
                gsDebugFormat(10, 0, 0x10, data_0210f34c);
                data += 16;
                len -= 16;
                e->mReceived(gt2GetRemoteIP(conn), ((u16 (*)(void *))gt2GetRemotePort)(conn), data, len, (BOOL)param, e->mUserData);
                return;
            }
        }
    }
    if (nn->mAppReceivedData != NULL) {
        gsDebugFormat(10, 0, 0x10, data_0210f374);
        ((UnkCb_0209e180)nn->mAppReceivedData)(gt2GetRemoteIP(conn), ((u16 (*)(void *))gt2GetRemotePort)(conn), data, len, param, nn->mAppUserData);
    }
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

BOOL gsUdpUnrecognizedMsgCB(void *unused, u32 ip, u16 port, void *a, void *b) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    char buf[0x18];
    BOOL ret;
    char *str;
    if (nn->mAppUnrecognized != 0) {
        str = gt2AddressToString(ip, port, buf);
        ret = FALSE;
        gsDebugFormat(10, 0, 0x10, data_0210f3b4, str);
        if (nn->mAppUnrecognized(ip, port, a, (s32)b, nn->mAppUserData) != 0) {
            ret = TRUE;
        }
        return ret;
    }
    return FALSE;
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

void gsUdpConnAttemptCB(void *unused, void *conn, u32 ip, u16 port, void *arg, const u8 *data, s32 len) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    UnkEnt_0209e2d0 ent;
    char buf[24];
    GT2ConnectionCallbacks cbs;
    gsDebugFormat(10, 0, 0x10, data_0210f3ec, gt2AddressToString(ip, port, buf));
    if (len >= 16) {
        __memcpy(&ent.name, data, sizeof(ent.name));
        ent.ip = ip;
        ent.port = port;
        ent.conn = conn;
        ArrayAppend((u8 *)nn->mRemotePeers, (s32)&ent);
        if (ArraySearch(nn->mMsgHandlers, &ent.name, ((s32 (*)(const void *, const void *))gsUdpMsgHandlerCompare), 0, 0) != -1) {
            cbs.closed = (void *)gsUdpClosedRoutingCB;
            cbs.connected = (void *)gsUdpConnectedRoutingCB;
            cbs.ping = (void *)gsUdpPingRoutingCB;
            cbs.received = (void *)gsUdpReceivedRoutingCB;
            ((void (*)(void *, GT2ConnectionCallbacks *))gt2Accept)(ent.conn, &cbs);
            gsDebugFormat(10, 0, 0x10, data_0210f418);
            return;
        }
    }
    if (nn->mAppConnAttempt != NULL) {
        gsDebugFormat(10, 0, 0x10, data_0210f45c, gt2AddressToString(ip, port, buf));
        ((UnkCb_0209e2d0)nn->mAppConnAttempt)(ip, port, arg, data, len, nn->mAppUserData);
        return;
    }
    ((void (*)(void *, s32, s32))gt2Reject)(conn, 0, 0);
    ArrayRemoveAt((u8 *)nn->mRemotePeers, ArrayLength((u8 *)nn->mRemotePeers) - 1);
}

s32 gsUdpEngineIsInitialized(void) {
    s32 t0 = gsUdpEngineGetEngine();
    return *(u32 *)((u8 *)t0 + 0xc);
}

s32 gsUdpEngineInitialize(u16 port, u32 a1, u32 a2, void *cb24, void *cb10, void *cb14, void *cb18, void *cb1c,
                  void *cb28, void *cb20, void *param) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    char buf[24];
    s32 err;
    if (a1 == 0) {
        a1 = 0x5dc;
    }
    if (a2 == 0) {
        a2 = 0x5b4;
    }
    nn->mAppNetworkError = cb24;
    nn->mAppUnrecognized = cb28;
    nn->mAppConnected = cb10;
    nn->mAppClosed = cb14;
    nn->mAppPingReply = cb18;
    nn->mAppReceivedData = cb1c;
    nn->mAppConnAttempt = cb20;
    gt2AddressToString(0, port, buf);
    err = gt2CreateSocket(nn, buf, a2, a1, (s32)gsUdpSocketError);
    if (err != 0) {
        gsDebugFormat(10, 0, 2, data_0210f4a4, err);
        return 3;
    }
    nn->mRemotePeers = ArrayNew(0xc, 1, NULL);
    if (nn->mRemotePeers == NULL) {
        gsDebugFormat(10, 2, 1, data_0210f4dc);
        return 1;
    }
    nn->mMsgHandlers = ArrayNew(0x3c, 1, ((void (*)(void *))gsUdpMsgHandlerFree));
    if (nn->mMsgHandlers == NULL) {
        gsDebugFormat(10, 2, 1, data_0210f4dc);
        return 1;
    }
    gt2SetUnrecognizedMessageCallback(nn->mSocket, (s32)gsUdpUnrecognizedMsgCB);
    ((void (*)(void *, void *))gt2Listen)(nn->mSocket, (void *)gsUdpConnAttemptCB);
    nn->mLocalAddr = gt2GetLocalIP(nn->mSocket);
    nn->mLocalPort = gt2GetLocalPort(nn->mSocket);
    nn->mAppPendingConnections = 0;
    nn->mInitialized = 1;
    if (param != NULL) {
        nn->mAppUserData = param;
    } else {
        nn->mAppUserData = NULL;
    }
    return 0;
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

s32 gsUdpEngineGetPeerState(u32 ip, u16 port, s32 *out) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    GSUdpRemotePeer key;
    s32 idx;
    if (nn->mInitialized == 0) {
        gsDebugFormat(10, 3, 0xf, data_0210f4fc);
        *out = 3;
        return 11;
    }
    key.mAddr = ip;
    key.mPort = port;
    idx = ArraySearch(nn->mRemotePeers, &key, ((s32 (*)(const void *, const void *))gsUdpRemotePeerCompare), 0, 0);
    if (idx == -1) {
        *out = 3;
        return 0;
    }
    *out = gt2GetConnectionState(((GSUdpRemotePeer *)ArrayNth(nn->mRemotePeers, idx))->mConnection);
    return 0;
}

s32 gsUdpEngineStartTalkingToPeer(u32 ip, u16 port, const char *name, void *arg) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    char buf[24];
    GSUdpRemotePeer c;
    UnkKey_0209e558 key;
    GT2ConnectionCallbacks cbs;
    void *last;
    s32 idx;
    s32 st;
    GSUdpRemotePeer *e4;
    if (nn->mInitialized == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (ip == 0 || port == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f524);
        return 10;
    }
    c.mPort = port;
    c.mAddr = ip;
    idx = ArraySearch(nn->mRemotePeers, &c, ((s32 (*)(const void *, const void *))gsUdpRemotePeerCompare), 0, 0);
    if (idx != -1) {
        e4 = (GSUdpRemotePeer *)ArrayNth(nn->mRemotePeers, idx);
        st = gt2GetConnectionState(e4->mConnection);
        if (st == 1) {
            gsDebugFormat(10, 0, 0xf, data_0210f558);
            return 5;
        }
        if (st == 0) {
            key.name = *(const UnkName_0209e558 *)name;
            idx = ArraySearch(nn->mMsgHandlers, &key, ((s32 (*)(const void *, const void *))gsUdpMsgHandlerCompare), 0, 0);
            if (idx != -1) {
                ArrayAppend((u8 *)((GSUdpMsgHandler *)ArrayNth(nn->mMsgHandlers, idx))->mPendingConnections, (s32)e4);
            }
        }
    } else {
        gt2AddressToString(ip, port, buf);
        cbs.closed = (void *)gsUdpClosedRoutingCB;
        cbs.connected = (void *)gsUdpConnectedRoutingCB;
        cbs.ping = (void *)gsUdpPingRoutingCB;
        cbs.received = (void *)gsUdpReceivedRoutingCB;
        gt2Connect(nn->mSocket, (Conn_020ad554 **)&c.mConnection, buf, (s32)name, 16, (s32)arg, (s32)&cbs, 0);
        ArrayAppend((u8 *)nn->mRemotePeers, (s32)&c);
        key.name = *(const UnkName_0209e558 *)name;
        idx = ArraySearch(nn->mMsgHandlers, &key, ((s32 (*)(const void *, const void *))gsUdpMsgHandlerCompare), 0, 0);
        if (idx != -1) {
            last = ArrayNth(nn->mRemotePeers, ArrayLength((u8 *)nn->mRemotePeers) - 1);
            ArrayAppend((u8 *)((GSUdpMsgHandler *)ArrayNth(nn->mMsgHandlers, idx))->mPendingConnections, (s32)&last);
        } else {
            nn->mAppPendingConnections++;
        }
    }
    return 0;
}

s32 gsUdpEngineSendMessage(u32 ip, u16 port, const char *name, const void *data, s32 len, s32 reliable) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    GSUdpRemotePeer c;
    char buf[24];
    s32 total;
    s32 idx;
    GSUdpRemotePeer *e;
    u8 *p;
    s32 r;
    if (nn->mInitialized == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (name[0] != 0) {
        total = len + 16;
    } else {
        total = len;
    }
    c.mAddr = ip;
    c.mPort = port;
    idx = ArraySearch(nn->mRemotePeers, &c, ((s32 (*)(const void *, const void *))gsUdpRemotePeerCompare), 0, 0);
    if (idx == -1) {
        gt2AddressToString(ip, port, buf);
        gsDebugFormat(10, 0, 2, data_0210f594, buf);
        return 4;
    }
    e = (GSUdpRemotePeer *)ArrayNth(nn->mRemotePeers, idx);
    if (total > gt2GetOutgoingBufferSize(e->mConnection) && reliable != 0) {
        gsDebugFormat(10, 0, 2, data_0210f5c8);
        return 12;
    }
    p = ((void * (*)(u32))gsimalloc)(total);
    *(UnkName_0209e6d4 *)p = *(const UnkName_0209e6d4 *)name;
    memcpy(p + 16, data, len);
    r = gt2Send(e->mConnection, p, total, reliable);
    gsifree((s32)p);
    return r != 0 ? 8 : 0;
}

s32 gsUdpEngineThink(void) {
    s32 t0 = gsUdpEngineGetEngine();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        gsDebugFormat(0xa, 0, 0xf, data_0210f4fc);
        return 3;
    }
    gt2Think(*(u32 *)t0);
    return 0;
}

s32 gsUdpEngineShutdown(void) {
    s32 t0 = gsUdpEngineGetEngine();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        gsDebugFormat(0xa, 0, 0xf, data_0210f4fc);
        return 3;
    }
    gt2CloseSocket(*(u32 *)t0);
    ArrayFree((DArrayImplementation *)*(u32 *)((u8 *)t0 + 0x8));
    ArrayFree((DArrayImplementation *)*(u32 *)((u8 *)t0 + 0x4));
    *(u32 *)((u8 *)t0 + 0xc) = 0;
    return 0;
}

s32 gsUdpEngineGetLocalPort(void) {
    s32 t0 = gsUdpEngineGetEngine();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        gsDebugFormat(0xa, 0, 1, data_0210f4fc);
        return 0;
    }
    return *(u16 *)((u8 *)t0 + 0x38);
}

s32 gsUdpEngineAddMsgHandler(const char *name, const char *name2, void *cb34, void *cb2c, void *cb24, void *cb30,
                  void *cb28, void *param) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    GSUdpMsgHandler e;
    if (nn->mInitialized == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (name[0] == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f600);
        return 10;
    }
    if (name2[0] == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f624);
        return 10;
    }
    e.mConnected = cb2c;
    e.mClosed = cb24;
    e.mNetworkError = cb34;
    e.mPingReply = cb30;
    e.mReceived = cb28;
    e.mInitialMsg = *(const GSUdpMsgName *)name;
    e.mHeader = *(const GSUdpMsgName *)name2;
    e.mPendingConnections = ArrayNew(4, 1, NULL);
    if (e.mPendingConnections == NULL) {
        gsDebugFormat(10, 2, 1, data_0210f4dc);
        return 1;
    }
    e.mUserData = param;
    ArrayAppend((u8 *)nn->mMsgHandlers, (s32)&e);
    return 0;
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

s32 gsUdpEngineRemoveMsgHandler(const char *name) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    UnkKey_0209e930 key;
    s32 idx;
    if (nn->mInitialized == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (name == 0 || name[0] == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f644);
        return 10;
    }
    key.name = *(const UnkName_0209e930 *)name;
    idx = ArraySearch(nn->mMsgHandlers, &key, ((s32 (*)(const void *, const void *))gsUdpMsgHandlerCompare2), 0, 0);
    if (idx != -1) {
        ArrayDeleteAt((s32)nn->mMsgHandlers, idx);
    }
    return 0;
}

s32 gsUdpEngineNoMoreMsgHandlers(void) {
    s32 t0 = gsUdpEngineGetEngine();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        gsDebugFormat(0xa, 0, 0xf, data_0210f4fc);
        return 1;
    }
    s32 t1 = ArrayLength((u8 *)*(u32 *)((u8 *)t0 + 0x8));
    if (t1 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

BOOL gsUdpEngineNoApp(void) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    if (nn->mInitialized == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return TRUE;
    }
    if (nn->mAppClosed != 0 || nn->mAppConnAttempt != 0 || nn->mAppConnected != 0 || nn->mAppNetworkError != 0 || nn->mAppPingReply != 0 || nn->mAppReceivedData != 0 || nn->mAppUnrecognized != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */

#pragma thumb on

s32 gsUdpEngineGetPeerOutBufferFreeSpace(u32 ip, u16 port) {
    GSUdpEngineObject *nn = (GSUdpEngineObject *)gsUdpEngineGetEngine();
    GSUdpRemotePeer key;
    s32 idx;
    s32 ret = 0;
    if (nn->mInitialized == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 0;
    }
    key.mAddr = ip;
    key.mPort = port;
    idx = ArraySearch(nn->mRemotePeers, &key, ((s32 (*)(const void *, const void *))gsUdpRemotePeerCompare), 0, 0);
    if (idx != -1) {
        ret = gt2GetOutgoingBufferFreeSpace(((GSUdpRemotePeer *)ArrayNth(nn->mRemotePeers, idx))->mConnection);
        return ret;
    }
    return ret;
}

#pragma thumb reset

