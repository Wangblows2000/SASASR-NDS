#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

extern char data_0210f4fc[];
extern char data_0210f594[];
extern char data_0210f5c8[];

typedef struct UnkStruct_0209e6d4 {
    void *sock;         /* 0x00 */
    W33Arr *list4;      /* 0x04 */
    W33Arr *list;       /* 0x08 */
    s32 init;           /* 0x0c */
} UnkStruct_0209e6d4;

typedef struct UnkConn_0209e6d4 {
    u32 ip;             /* 0x00 */
    u16 port;           /* 0x04 */
    void *conn;         /* 0x08 */
} UnkConn_0209e6d4;

typedef struct {
    char c[16];
} UnkName_0209e6d4;

UnkStruct_0209e6d4 *gsUdpEngineGetEngine(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *gt2AddressToString(u32 ip, u16 port, char *buf);
s32 gt2GetOutgoingBufferSize(void *conn);
s32 gt2Send(void *conn, const void *buf, s32 size, s32 flag);
void memcpy(void *dst, const void *src, u32 n);
s32 gsUdpRemotePeerCompare(const void *a, const void *b);

s32 gsUdpEngineSendMessage(u32 ip, u16 port, const char *name, const void *data, s32 len, s32 reliable) {
    UnkStruct_0209e6d4 *nn = gsUdpEngineGetEngine();
    UnkConn_0209e6d4 c;
    char buf[24];
    s32 total;
    s32 idx;
    UnkConn_0209e6d4 *e;
    u8 *p;
    s32 r;
    if (nn->init == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (name[0] != 0) {
        total = len + 16;
    } else {
        total = len;
    }
    c.ip = ip;
    c.port = port;
    idx = ArraySearch(nn->list4, &c, gsUdpRemotePeerCompare, 0, 0);
    if (idx == -1) {
        gt2AddressToString(ip, port, buf);
        gsDebugFormat(10, 0, 2, data_0210f594, buf);
        return 4;
    }
    e = (UnkConn_0209e6d4 *)ArrayNth(nn->list4, idx);
    if (total > gt2GetOutgoingBufferSize(e->conn) && reliable != 0) {
        gsDebugFormat(10, 0, 2, data_0210f5c8);
        return 12;
    }
    p = gsimalloc(total);
    *(UnkName_0209e6d4 *)p = *(const UnkName_0209e6d4 *)name;
    memcpy(p + 16, data, len);
    r = gt2Send(e->conn, p, total, reliable);
    gsifree(p);
    return r != 0 ? 8 : 0;
}

#pragma thumb reset
