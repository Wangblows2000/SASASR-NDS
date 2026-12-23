#ifndef W34_NN_H
#define W34_NN_H
#include <nitro/types.h>
#include "w33/darr.h"
#ifdef __cplusplus
extern "C" {
#endif

/* element of the list at +8 of the sUdpEngine_gsUdpEngine object */
typedef struct W34NnEnt {
    u8 pad0[0x30];
    void (*cb30)(u32 ip, u16 port, void *data, void *param); /* 0x30 */
    void (*cb34)(s32 reason, void *param);                   /* 0x34 */
    void *param38;                                            /* 0x38 */
} W34NnEnt;

/* sUdpEngine_gsUdpEngine, returned by gsUdpEngineGetEngine */
typedef struct W34Nn {
    u8 pad0[4];
    W33Arr *list4;                                            /* 0x04 */
    W33Arr *list;                                             /* 0x08 */
    s32 init;                                                 /* 0x0c */
    void *cb10;                                               /* 0x10 */
    void *cb14;                                               /* 0x14 */
    void (*cb18)(u32 ip, u16 port, void *data, void *param); /* 0x18 */
    void *cb1c;                                               /* 0x1c */
    void *cb20;                                               /* 0x20 */
    void (*cb24)(s32 reason, void *param);                   /* 0x24 */
    s32 (*cb28)(u32 ip, u16 port, void *a, void *b, void *param); /* 0x28 */
    void *param2c;                                            /* 0x2c */
} W34Nn;

W34Nn *gsUdpEngineGetEngine(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
u32 gt2GetRemoteIP(void *addr);
u16 gt2GetRemotePort(void *addr);
char *gt2AddressToString(u32 ip, u16 port, char *buf);
s32 gt2GetConnectionState(void *p);
void ArrayDeleteAt(W33Arr *a, s32 n);

#ifdef __cplusplus
}
#endif
#endif
