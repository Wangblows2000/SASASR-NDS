#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f3ec[];
extern char data_0210f418[];
extern char data_0210f45c[];

typedef struct {
    char c[16];
} UnkName_0209e2d0;

typedef struct UnkEnt_0209e2d0 {
    u32 ip;                 /* 0x00 */
    u16 port;               /* 0x04 */
    void *conn;             /* 0x08 */
    UnkName_0209e2d0 name;  /* 0x0c */
    u8 pad1C[0x48 - 0x1c];
} UnkEnt_0209e2d0;

typedef struct UnkCbs_0209e2d0 {
    void *cb0;
    void *cb4;
    void *cb8;
    void *cbC;
} UnkCbs_0209e2d0;

typedef void (*UnkCb_0209e2d0)(u32 ip, u16 port, void *arg, const u8 *data, s32 len, void *param);

void *__memcpy(void *, const void *, unsigned long);
void ArrayAppend(W33Arr *a, const void *elem);
void ArrayRemoveAt(W33Arr *a, s32 n);
void gt2Accept(void *conn, UnkCbs_0209e2d0 *cbs);
void gt2Reject(void *conn, s32 a, s32 b);
s32 gsUdpMsgHandlerCompare(const void *a, const void *b);
void gsUdpClosedRoutingCB(void *conn, s32 reason);
void gsUdpConnectedRoutingCB(void);
void gsUdpPingRoutingCB(void);
void gsUdpReceivedRoutingCB(void *conn, const u8 *data, s32 len, void *param);

void gsUdpConnAttemptCB(void *unused, void *conn, u32 ip, u16 port, void *arg, const u8 *data, s32 len) {
    W34Nn *nn = gsUdpEngineGetEngine();
    UnkEnt_0209e2d0 ent;
    char buf[24];
    UnkCbs_0209e2d0 cbs;
    gsDebugFormat(10, 0, 0x10, data_0210f3ec, gt2AddressToString(ip, port, buf));
    if (len >= 16) {
        __memcpy(&ent.name, data, sizeof(ent.name));
        ent.ip = ip;
        ent.port = port;
        ent.conn = conn;
        ArrayAppend(nn->list4, &ent);
        if (ArraySearch(nn->list, &ent.name, gsUdpMsgHandlerCompare, 0, 0) != -1) {
            cbs.cb8 = (void *)gsUdpClosedRoutingCB;
            cbs.cb0 = (void *)gsUdpConnectedRoutingCB;
            cbs.cbC = (void *)gsUdpPingRoutingCB;
            cbs.cb4 = (void *)gsUdpReceivedRoutingCB;
            gt2Accept(ent.conn, &cbs);
            gsDebugFormat(10, 0, 0x10, data_0210f418);
            return;
        }
    }
    if (nn->cb20 != NULL) {
        gsDebugFormat(10, 0, 0x10, data_0210f45c, gt2AddressToString(ip, port, buf));
        ((UnkCb_0209e2d0)nn->cb20)(ip, port, arg, data, len, nn->param2c);
        return;
    }
    gt2Reject(conn, 0, 0);
    ArrayRemoveAt(nn->list4, ArrayLength(nn->list4) - 1);
}

#pragma thumb reset
