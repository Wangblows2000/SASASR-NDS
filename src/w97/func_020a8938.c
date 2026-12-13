#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct {
    void *cb;
    void *param;
} Cb_020a8938;

typedef struct {
    s32 type;           /* 0x00 */
    u8 pad4[8];
    Cb_020a8938 cb;     /* 0x0c */
    u8 pad14[8];
    s32 result;         /* 0x1c */
} Op_020a8938;

typedef struct {
    u8 pad0[0x1a0];
    s32 f1a0;           /* 0x1a0 */
    u8 pad1a4[0x5b8 - 0x1a4];
    s32 f5b8;           /* 0x5b8 */
} Conn_020a8938;

typedef struct { s32 result; s32 profile; u8 pad[0x18]; } Arg0_020a8938;
typedef struct { s32 result; s32 profile; } Arg1_020a8938;
typedef struct { s32 result; u8 pad[0x200]; } Arg2_020a8938;
typedef struct { s32 result; s32 a; s32 b; s32 c; } Arg3_020a8938;
typedef struct { s32 result; } Arg4_020a8938;

extern char data_02110c68[];

void *func_0209c67c(u32 size);
void func_020e12e0(void *dst, s32 c, u32 n);
s32 func_020a5e08(Conn_020a8938 **c, Cb_020a8938 cb, void *arg, const Op_020a8938 *op, s32 type);

s32 func_020a8938(Conn_020a8938 **conn, const Op_020a8938 *op) {
    Cb_020a8938 cb;
    Conn_020a8938 *o;
    o = *conn;
    cb = op->cb;
    s32 r;

    if (cb.cb != NULL) {
    switch (op->type) {
    case 0: {
        Arg0_020a8938 *a = func_0209c67c(sizeof(Arg0_020a8938));
        if (a == NULL) {
            func_020abe88((W97Conn **)conn, data_02110c68);
            return 1;
        }
        func_020e12e0(a, 0, sizeof(Arg0_020a8938));
        a->result = op->result;
        if (o->f5b8 == 0x201) {
            a->profile = o->f1a0;
            o->f1a0 = 0;
        }
        r = func_020a5e08(conn, cb, a, op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 1: {
        Arg1_020a8938 *a = func_0209c67c(sizeof(Arg1_020a8938));
        if (a == NULL) {
            func_020abe88((W97Conn **)conn, data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg1_020a8938));
        a->result = op->result;
        r = func_020a5e08(conn, cb, a, op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 5: {
        Arg1_020a8938 *a = func_0209c67c(sizeof(Arg1_020a8938));
        if (a == NULL) {
            func_020abe88((W97Conn **)conn, data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg1_020a8938));
        a->result = op->result;
        r = func_020a5e08(conn, cb, a, op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 2: {
        Arg2_020a8938 *a = func_0209c67c(sizeof(Arg2_020a8938));
        if (a == NULL) {
            func_020abe88((W97Conn **)conn, data_02110c68);
            return 1;
        }
        func_020e12e0(a, 0, sizeof(Arg2_020a8938));
        a->result = op->result;
        r = func_020a5e08(conn, cb, a, op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 3: {
        Arg3_020a8938 *a = func_0209c67c(sizeof(Arg3_020a8938));
        if (a == NULL) {
            func_020abe88((W97Conn **)conn, data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg3_020a8938));
        a->result = op->result;
        a->c = 0;
        r = func_020a5e08(conn, cb, a, op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 4: {
        Arg4_020a8938 *a = func_0209c67c(sizeof(Arg4_020a8938));
        if (a == NULL) {
            func_020abe88((W97Conn **)conn, data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg4_020a8938));
        a->result = op->result;
        r = func_020a5e08(conn, cb, a, op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 6: {
        Arg4_020a8938 *a = func_0209c67c(sizeof(Arg4_020a8938));
        if (a == NULL) {
            func_020abe88((W97Conn **)conn, data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg4_020a8938));
        a->result = op->result;
        r = func_020a5e08(conn, cb, a, op, 0);
        if (r != 0)
            return r;
        break;
    }
    }
    }
    return 0;
}

#pragma thumb reset
