#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

extern char data_0210f4fc[];
extern char data_0210f524[];
extern char data_0210f558[];

typedef struct UnkStruct_0209e558 {
    void *sock;         /* 0x00 */
    W33Arr *list4;      /* 0x04 */
    W33Arr *list;       /* 0x08 */
    s32 init;           /* 0x0c */
    u8 pad10[0x30 - 0x10];
    s32 unk30;          /* 0x30 */
} UnkStruct_0209e558;

typedef struct UnkConn_0209e558 {
    u32 ip;             /* 0x00 */
    u16 port;           /* 0x04 */
    void *conn;         /* 0x08 */
} UnkConn_0209e558;

typedef struct {
    char c[16];
} UnkName_0209e558;

typedef struct UnkKey_0209e558 {
    UnkName_0209e558 name;  /* 0x00 */
    u8 pad10[0x3c - 0x10];
} UnkKey_0209e558;

typedef struct UnkEnt_0209e558 {
    u8 pad0[0x20];
    W33Arr *list20;     /* 0x20 */
} UnkEnt_0209e558;

typedef struct UnkCbs_0209e558 {
    void *cb0;
    void *cb4;
    void *cb8;
    void *cbC;
} UnkCbs_0209e558;

UnkStruct_0209e558 *gsUdpEngineGetEngine(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *gt2AddressToString(u32 ip, u16 port, char *buf);
s32 gt2GetConnectionState(void *p);
void ArrayAppend(W33Arr *a, const void *elem);
void gt2Connect(void *sock, void **out, char *addr, const char *name, s32 len, void *arg, UnkCbs_0209e558 *cbs, s32 unk);
s32 gsUdpRemotePeerCompare(const void *a, const void *b);
s32 gsUdpMsgHandlerCompare(const void *a, const void *b);
void gsUdpClosedRoutingCB(void *conn, s32 reason);
void gsUdpConnectedRoutingCB(void);
void gsUdpPingRoutingCB(void);
void gsUdpReceivedRoutingCB(void *conn, const u8 *data, s32 len, void *param);

s32 gsUdpEngineStartTalkingToPeer(u32 ip, u16 port, const char *name, void *arg) {
    UnkStruct_0209e558 *nn = gsUdpEngineGetEngine();
    char buf[24];
    UnkConn_0209e558 c;
    UnkKey_0209e558 key;
    UnkCbs_0209e558 cbs;
    void *last;
    s32 idx;
    s32 st;
    UnkConn_0209e558 *e4;
    if (nn->init == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (ip == 0 || port == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f524);
        return 10;
    }
    c.port = port;
    c.ip = ip;
    idx = ArraySearch(nn->list4, &c, gsUdpRemotePeerCompare, 0, 0);
    if (idx != -1) {
        e4 = (UnkConn_0209e558 *)ArrayNth(nn->list4, idx);
        st = gt2GetConnectionState(e4->conn);
        if (st == 1) {
            gsDebugFormat(10, 0, 0xf, data_0210f558);
            return 5;
        }
        if (st == 0) {
            key.name = *(const UnkName_0209e558 *)name;
            idx = ArraySearch(nn->list, &key, gsUdpMsgHandlerCompare, 0, 0);
            if (idx != -1) {
                ArrayAppend(((UnkEnt_0209e558 *)ArrayNth(nn->list, idx))->list20, e4);
            }
        }
    } else {
        gt2AddressToString(ip, port, buf);
        cbs.cb8 = (void *)gsUdpClosedRoutingCB;
        cbs.cb0 = (void *)gsUdpConnectedRoutingCB;
        cbs.cbC = (void *)gsUdpPingRoutingCB;
        cbs.cb4 = (void *)gsUdpReceivedRoutingCB;
        gt2Connect(nn->sock, &c.conn, buf, name, 16, arg, &cbs, 0);
        ArrayAppend(nn->list4, &c);
        key.name = *(const UnkName_0209e558 *)name;
        idx = ArraySearch(nn->list, &key, gsUdpMsgHandlerCompare, 0, 0);
        if (idx != -1) {
            last = ArrayNth(nn->list4, ArrayLength(nn->list4) - 1);
            ArrayAppend(((UnkEnt_0209e558 *)ArrayNth(nn->list, idx))->list20, &last);
        } else {
            nn->unk30++;
        }
    }
    return 0;
}

#pragma thumb reset
