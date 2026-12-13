#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct {
    void *cb;
    void *param;
} Cb_020a5268;

typedef struct Op_020a5268 {
    u8 pad0[4];
    void *param;                    /* 0x04 */
    void *cb;                       /* 0x08 */
    struct Op_020a5268 *next;       /* 0x0c */
    s32 type;                       /* 0x10 */
} Op_020a5268;

typedef struct {
    u8 pad0[0x10];
    u32 id;                         /* 0x10 */
    u8 pad14[0x44 - 0x14];
    Op_020a5268 *ops;               /* 0x44 */
} Peer_020a5268;

typedef struct {
    u32 id;
    char **keys;
    char **vals;
    s32 count;
} Arg_020a5268;

typedef struct {
    u8 pad0[0x38];
    void *keys;                     /* 0x38 */
} Info_020a5268;

typedef struct {
    u8 pad0[0xc];
    Info_020a5268 *info;            /* 0x0c */
} Prof_020a5268;

extern char data_021102dc[];
extern char data_021102d8[];
extern char data_021102f0[];
extern char data_021102f8[];

BOOL func_020a9d04(W97Conn **c, u32 id, Prof_020a5268 **out);
s32 func_020e3870(const char *a, const char *b);
void *func_0209c67c(u32 size);
s32 func_020a5e08(W97Conn **c, Cb_020a5268 cb, void *arg, void *op, s32 type);
void func_020a9a44(Peer_020a5268 *p, Op_020a5268 *op);
void func_020abd90(W97Conn **c, const char *s, s32 *pos, char *key, char *val);
u32 func_020e378c(const char *s);
void func_0209c2f4(const char *src, char *dst, s32 len, s32 *outLen, s32 mode);
char *func_0209c140(const char *s);
s32 func_020a86a4(W97Conn **c, void *tab, const char *key, s32 *found);
void func_020a85e8(W97Conn **c, void *tab, const char *key, const char *val);
void func_020a863c(W97Conn **c, void *tab, const char *key, const char *val);

s32 func_020a5268(W97Conn **conn, Peer_020a5268 *peer, char *data) {
    char key[0x200];
    char val[0x200];
    char dkey[0x200];
    char dval[0x200];
    Prof_020a5268 *prof;
    Cb_020a5268 cb1;
    s32 len;
    s32 pos;
    s32 found;
    Cb_020a5268 cb2;
    Cb_020a5268 cb3;
    s32 count;
    char **keys;
    char **vals;
    Op_020a5268 *op;
    Arg_020a5268 *arg;
    s32 i;

    if (!func_020a9d04(conn, peer->id, &prof)) {
        func_020abe88(conn, data_021102dc);
        return 2;
    }
    if (func_020e3870(data, data_021102d8) == 0) {
        for (op = peer->ops; op != NULL; op = op->next) {
            if (op->type == 0x68)
                break;
        }
        if (op == NULL)
            return 0;
        if (op->type == 0x68 && op->cb != NULL) {
            arg = func_0209c67c(0x10);
            cb1.cb = op->cb;
            cb1.param = op->param;
            arg->keys = NULL;
            arg->count = 0;
            arg->vals = NULL;
            arg->id = peer->id;
            func_020a5e08(conn, cb1, arg, NULL, 0);
            func_020a9a44(peer, op);
        }
    } else {
        i = 0;
        len = 0;
        pos = 0;
        found = 0;
        func_020abd90(conn, data, &pos, key, val);
        if (func_020e3870(key, data_021102f0) != 0) {
            func_020abe6c(conn, 1, data_021102f8);
            func_020a5dac(conn, 3, 0);
            return 3;
        }
        count = func_020e49ac(val);
        if (count == 0) {
            for (op = peer->ops; op != NULL; op = op->next) {
                if (op->type == 0x68)
                    break;
            }
            if (op == NULL)
                return 0;
            if (op->type == 0x68 && op->cb != NULL) {
                arg = func_0209c67c(0x10);
                cb2.cb = op->cb;
                cb2.param = op->param;
                arg->keys = NULL;
                arg->count = 0;
                arg->vals = NULL;
                arg->id = peer->id;
                func_020a5e08(conn, cb2, arg, NULL, 0);
                func_020a9a44(peer, op);
            }
        } else {
            keys = func_0209c67c(count * 4);
            vals = func_0209c67c(count * 4);
            for (i = 0; i < count; i++) {
                func_020abd90(conn, data, &pos, key, val);
                func_0209c2f4(key, dkey, func_020e378c(key), &len, 2);
                dkey[len] = 0;
                func_0209c2f4(val, dval, func_020e378c(val), &len, 2);
                dval[len] = 0;
                keys[i] = func_0209c140(dkey);
                vals[i] = func_0209c140(dval);
                if (func_020a86a4(conn, prof->info->keys, dkey, &found) == 0 && found == 0)
                    func_020a85e8(conn, prof->info->keys, dkey, dval);
                else
                    func_020a863c(conn, prof->info->keys, dkey, dval);
            }
            for (op = peer->ops; op != NULL; op = op->next) {
                if (op->type == 0x68)
                    break;
            }
            if (op == NULL)
                return 0;
            if (op->type == 0x68 && op->cb != NULL) {
                arg = func_0209c67c(0x10);
                cb3.cb = op->cb;
                cb3.param = op->param;
                arg->count = count;
                arg->keys = keys;
                arg->vals = vals;
                arg->id = peer->id;
                func_020a5e08(conn, cb3, arg, NULL, 0xe);
                func_020a9a44(peer, op);
            }
        }
    }
    return 0;
}

#pragma thumb reset
