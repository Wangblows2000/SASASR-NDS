#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

extern char data_0210f4a4[];
extern char data_0210f4dc[];

typedef struct UnkStruct_0209e3e0 {
    void *sock;         /* 0x00 */
    W33Arr *list4;      /* 0x04 */
    W33Arr *list;       /* 0x08 */
    s32 init;           /* 0x0c */
    void *cb10;         /* 0x10 */
    void *cb14;         /* 0x14 */
    void *cb18;         /* 0x18 */
    void *cb1c;         /* 0x1c */
    void *cb20;         /* 0x20 */
    void *cb24;         /* 0x24 */
    void *cb28;         /* 0x28 */
    void *param2c;      /* 0x2c */
    s32 unk30;          /* 0x30 */
    u32 ip;             /* 0x34 */
    u16 port;           /* 0x38 */
} UnkStruct_0209e3e0;

UnkStruct_0209e3e0 *gsUdpEngineGetEngine(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *gt2AddressToString(u32 ip, u16 port, char *buf);
s32 gt2CreateSocket(UnkStruct_0209e3e0 *nn, char *addr, u32 a, u32 b, void *cb);
void gt2SetUnrecognizedMessageCallback(void *sock, void *cb);
void gt2Listen(void *sock, void *cb);
u32 gt2GetLocalIP(void *sock);
u16 gt2GetLocalPort(void *sock);
void gsUdpSocketError(void);
void gsUdpMsgHandlerFree(void *);
void gsUdpUnrecognizedMsgCB(void);
void gsUdpConnAttemptCB(void);

s32 gsUdpEngineInitialize(u16 port, u32 a1, u32 a2, void *cb24, void *cb10, void *cb14, void *cb18, void *cb1c,
                  void *cb28, void *cb20, void *param) {
    UnkStruct_0209e3e0 *nn = gsUdpEngineGetEngine();
    char buf[24];
    s32 err;
    if (a1 == 0) {
        a1 = 0x5dc;
    }
    if (a2 == 0) {
        a2 = 0x5b4;
    }
    nn->cb24 = cb24;
    nn->cb28 = cb28;
    nn->cb10 = cb10;
    nn->cb14 = cb14;
    nn->cb18 = cb18;
    nn->cb1c = cb1c;
    nn->cb20 = cb20;
    gt2AddressToString(0, port, buf);
    err = gt2CreateSocket(nn, buf, a2, a1, (void *)gsUdpSocketError);
    if (err != 0) {
        gsDebugFormat(10, 0, 2, data_0210f4a4, err);
        return 3;
    }
    nn->list4 = ArrayNew(0xc, 1, NULL);
    if (nn->list4 == NULL) {
        gsDebugFormat(10, 2, 1, data_0210f4dc);
        return 1;
    }
    nn->list = ArrayNew(0x3c, 1, gsUdpMsgHandlerFree);
    if (nn->list == NULL) {
        gsDebugFormat(10, 2, 1, data_0210f4dc);
        return 1;
    }
    gt2SetUnrecognizedMessageCallback(nn->sock, (void *)gsUdpUnrecognizedMsgCB);
    gt2Listen(nn->sock, (void *)gsUdpConnAttemptCB);
    nn->ip = gt2GetLocalIP(nn->sock);
    nn->port = gt2GetLocalPort(nn->sock);
    nn->unk30 = 0;
    nn->init = 1;
    if (param != NULL) {
        nn->param2c = param;
    } else {
        nn->param2c = NULL;
    }
    return 0;
}

#pragma thumb reset
