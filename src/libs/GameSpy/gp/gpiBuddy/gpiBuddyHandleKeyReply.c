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

BOOL gpiGetProfile(W97Conn **c, u32 id, Prof_020a5268 **out);
s32 strcmp(const char *a, const char *b);
void *gsimalloc(u32 size);
s32 gpiAddCallback(W97Conn **c, Cb_020a5268 cb, void *arg, void *op, s32 type);
void gpiPeerRemoveOp(Peer_020a5268 *p, Op_020a5268 *op);
void gpiReadKeyAndValue(W97Conn **c, const char *s, s32 *pos, char *key, char *val);
u32 strlen(const char *s);
void B64Decode(const char *src, char *dst, s32 len, s32 *outLen, s32 mode);
char *goastrdup(const char *s);
s32 gpiStatusInfoCheckKey(W97Conn **c, void *tab, const char *key, s32 *found);
void gpiStatusInfoAddKey(W97Conn **c, void *tab, const char *key, const char *val);
void gpiStatusInfoSetKey(W97Conn **c, void *tab, const char *key, const char *val);

s32 gpiBuddyHandleKeyReply(W97Conn **conn, Peer_020a5268 *peer, char *data) {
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

    if (!gpiGetProfile(conn, peer->id, &prof)) {
        gpiSetErrorString(conn, data_021102dc);
        return 2;
    }
    if (strcmp(data, data_021102d8) == 0) {
        for (op = peer->ops; op != NULL; op = op->next) {
            if (op->type == 0x68)
                break;
        }
        if (op == NULL)
            return 0;
        if (op->type == 0x68 && op->cb != NULL) {
            arg = gsimalloc(0x10);
            cb1.cb = op->cb;
            cb1.param = op->param;
            arg->keys = NULL;
            arg->count = 0;
            arg->vals = NULL;
            arg->id = peer->id;
            gpiAddCallback(conn, cb1, arg, NULL, 0);
            gpiPeerRemoveOp(peer, op);
        }
    } else {
        i = 0;
        len = 0;
        pos = 0;
        found = 0;
        gpiReadKeyAndValue(conn, data, &pos, key, val);
        if (strcmp(key, data_021102f0) != 0) {
            gpiSetError(conn, 1, data_021102f8);
            gpiCallErrorCallback(conn, 3, 0);
            return 3;
        }
        count = atoi(val);
        if (count == 0) {
            for (op = peer->ops; op != NULL; op = op->next) {
                if (op->type == 0x68)
                    break;
            }
            if (op == NULL)
                return 0;
            if (op->type == 0x68 && op->cb != NULL) {
                arg = gsimalloc(0x10);
                cb2.cb = op->cb;
                cb2.param = op->param;
                arg->keys = NULL;
                arg->count = 0;
                arg->vals = NULL;
                arg->id = peer->id;
                gpiAddCallback(conn, cb2, arg, NULL, 0);
                gpiPeerRemoveOp(peer, op);
            }
        } else {
            keys = gsimalloc(count * 4);
            vals = gsimalloc(count * 4);
            for (i = 0; i < count; i++) {
                gpiReadKeyAndValue(conn, data, &pos, key, val);
                B64Decode(key, dkey, strlen(key), &len, 2);
                dkey[len] = 0;
                B64Decode(val, dval, strlen(val), &len, 2);
                dval[len] = 0;
                keys[i] = goastrdup(dkey);
                vals[i] = goastrdup(dval);
                if (gpiStatusInfoCheckKey(conn, prof->info->keys, dkey, &found) == 0 && found == 0)
                    gpiStatusInfoAddKey(conn, prof->info->keys, dkey, dval);
                else
                    gpiStatusInfoSetKey(conn, prof->info->keys, dkey, dval);
            }
            for (op = peer->ops; op != NULL; op = op->next) {
                if (op->type == 0x68)
                    break;
            }
            if (op == NULL)
                return 0;
            if (op->type == 0x68 && op->cb != NULL) {
                arg = gsimalloc(0x10);
                cb3.cb = op->cb;
                cb3.param = op->param;
                arg->count = count;
                arg->keys = keys;
                arg->vals = vals;
                arg->id = peer->id;
                gpiAddCallback(conn, cb3, arg, NULL, 0xe);
                gpiPeerRemoveOp(peer, op);
            }
        }
    }
    return 0;
}

#pragma thumb reset
