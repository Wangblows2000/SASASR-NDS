#include <nitro/types.h>

typedef struct {
    u8 pad0[0x50];
    s32 time;
    u8 pad54[6];
    u8 used;
    u8 pad5b;
} UnkEntry_020bec14;

typedef struct {
    u8 pad0[0x455];
    u8 state;
} UnkSsl_020bec14;

typedef struct {
    void *sock;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 padA[2];
    UnkSsl_020bec14 *ssl;
    s32 time;
} UnkConn_020bec14;

typedef struct UnkNode_020bec14 {
    u8 pad0[0x68];
    struct UnkNode_020bec14 *next;
    u8 pad6c[0xa4 - 0x6c];
    UnkConn_020bec14 *conn;
} UnkNode_020bec14;

typedef struct {
    u8 pad0[8];
    UnkNode_020bec14 *head;
} UnkList_020bec14;

extern UnkEntry_020bec14 data_02123fbc[4];
extern UnkList_020bec14 data_02129724;

s32 func_020d83fc(void);
void func_020d8410(s32 en);
void func_020d6da8(void *sock);

#pragma thumb on
void func_020bec14(s32 now) {
    s32 en;
    s32 i;
    UnkNode_020bec14 *n;
    en = func_020d83fc();
    for (i = 0; i < 4; i++) {
        UnkEntry_020bec14 *e = &data_02123fbc[i];
        if (e->used != 0 && now - e->time > 0x3bd)
            e->used = 0;
    }
    func_020d8410(en);
    for (n = data_02129724.head; n != NULL; n = n->next) {
        UnkConn_020bec14 *c = n->conn;
        if (c != NULL && c->sock != NULL && c->f9 != 0 && c->f8 == 4 && c->ssl->state < 8 &&
            now - c->time > 0xef && c->f4 == 2) {
            c->f8 = 0;
            c->f4 = 0;
            func_020d6da8(c->sock);
        }
    }
}
#pragma thumb reset
