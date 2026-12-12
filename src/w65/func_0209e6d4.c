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

UnkStruct_0209e6d4 *func_0209dd6c(void);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *func_020af190(u32 ip, u16 port, char *buf);
s32 func_020ad760(void *conn);
s32 func_020ad644(void *conn, const void *buf, s32 size, s32 flag);
void func_020e1294(void *dst, const void *src, u32 n);
s32 func_0209dd9c(const void *a, const void *b);

s32 func_0209e6d4(u32 ip, u16 port, const char *name, const void *data, s32 len, s32 reliable) {
    UnkStruct_0209e6d4 *nn = func_0209dd6c();
    UnkConn_0209e6d4 c;
    char buf[24];
    s32 total;
    s32 idx;
    UnkConn_0209e6d4 *e;
    u8 *p;
    s32 r;
    if (nn->init == 0) {
        func_0209c578(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (name[0] != 0) {
        total = len + 16;
    } else {
        total = len;
    }
    c.ip = ip;
    c.port = port;
    idx = func_0209af80(nn->list4, &c, func_0209dd9c, 0, 0);
    if (idx == -1) {
        func_020af190(ip, port, buf);
        func_0209c578(10, 0, 2, data_0210f594, buf);
        return 4;
    }
    e = (UnkConn_0209e6d4 *)func_0209ae60(nn->list4, idx);
    if (total > func_020ad760(e->conn) && reliable != 0) {
        func_0209c578(10, 0, 2, data_0210f5c8);
        return 12;
    }
    p = func_0209c67c(total);
    *(UnkName_0209e6d4 *)p = *(const UnkName_0209e6d4 *)name;
    func_020e1294(p + 16, data, len);
    r = func_020ad644(e->conn, p, total, reliable);
    func_0209c69c(p);
    return r != 0 ? 8 : 0;
}

#pragma thumb reset
