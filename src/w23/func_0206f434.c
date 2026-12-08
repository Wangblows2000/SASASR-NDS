#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

typedef struct {
    void *cb1;  /* 0x00 */
    void *cb2;  /* 0x04 */
    u8 a;       /* 0x08 */
    u8 b;       /* 0x09 */
    u8 pad[2];
    u32 c;      /* 0x0c */
    u8 d;       /* 0x10 */
} UnkStruct_0206f434;

void func_020d5174(void *dst, u8 val, u32 n);
s32 func_0206ece4(UnkStruct_0206f434 *req);
void func_02075758(s32 a, s32 b);
void func_020758c0(void);
void func_020758ec(void);

void func_0206f434(void) {
    UnkStruct_0206f434 req;
    W23Conn *w = data_0211bf70.conn;
    if (w != NULL) {
        if (w->phase == 1) {
        func_020d5174(&req, 0, sizeof(req));
        w = data_0211bf70.conn;
        req.a = w->param8;
        req.b = w->parama;
        req.c = w->paramc;
        req.cb1 = func_020758c0;
        req.cb2 = func_020758ec;
        req.d = w->param10;
        w->phase = 2;
        if (func_0206ece4(&req) == 0) {
            func_02075758(9, -0xc417);
        }
        }
    } else {
        func_02075758(9, -0xc417);
    }
}

#pragma thumb reset
