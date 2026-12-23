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

extern UnkEntry_020bec14 session[4];
extern UnkList_020bec14 OSi_ThreadInfo;

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 en);
void OS_WakeupThreadDirect(void *sock);

#pragma thumb on
void CPSi_SslPeriodical(s32 now) {
    s32 en;
    s32 i;
    UnkNode_020bec14 *n;
    en = OS_DisableInterrupts();
    for (i = 0; i < 4; i++) {
        UnkEntry_020bec14 *e = &session[i];
        if (e->used != 0 && now - e->time > 0x3bd)
            e->used = 0;
    }
    OS_RestoreInterrupts(en);
    for (n = OSi_ThreadInfo.head; n != NULL; n = n->next) {
        UnkConn_020bec14 *c = n->conn;
        if (c != NULL && c->sock != NULL && c->f9 != 0 && c->f8 == 4 && c->ssl->state < 8 &&
            now - c->time > 0xef && c->f4 == 2) {
            c->f8 = 0;
            c->f4 = 0;
            OS_WakeupThreadDirect(c->sock);
        }
    }
}
#pragma thumb reset
