#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f208[];
extern char data_0210f230[];
extern char data_0210f26c[];

typedef struct UnkEnt_0209de1c {
    u8 pad0[0x24];
    void (*cb24)(u32 ip, u16 port, s32 reason, void *param); /* 0x24 */
    u8 pad28[0x38 - 0x28];
    void *param38;                                            /* 0x38 */
} UnkEnt_0209de1c;

typedef struct UnkKey_0209de1c {
    u8 pad0[8];
    void *conn;
} UnkKey_0209de1c;

s32 func_0209ddb8(const void *a, const void *b);

void func_0209de1c(void *conn, s32 reason) {
    W34Nn *nn = func_0209dd6c();
    UnkKey_0209de1c key;
    char buf[24];
    s32 n;
    s32 i;
    UnkEnt_0209de1c *e;
    s32 idx;
    if (reason == 2 || reason == 3) {
        reason = 2;
    } else if (reason == 4) {
        reason = 3;
    }
    func_0209c578(10, 0, 0x10, data_0210f208, func_020af190(func_020ad750(conn), func_020ad754(conn), buf));
    i = 0;
    n = func_0209ae5c(nn->list);
    for (; i < n; i++) {
        e = (UnkEnt_0209de1c *)func_0209ae60(nn->list, i);
        if (e->cb24 != NULL) {
            func_0209c578(10, 0, 0x10, data_0210f230);
            e->cb24(func_020ad750(conn), func_020ad754(conn), reason, e->param38);
        }
    }
    if (nn->cb14 != NULL) {
        func_0209c578(10, 0, 0x10, data_0210f26c);
        ((void (*)(u32, u16, s32, void *))nn->cb14)(func_020ad750(conn), func_020ad754(conn), reason, nn->param2c);
    }
    key.conn = conn;
    idx = func_0209af80(nn->list4, &key, func_0209ddb8, 0, 0);
    if (idx != -1) {
        func_0209af3c(nn->list4, idx);
    }
}

#pragma thumb reset
