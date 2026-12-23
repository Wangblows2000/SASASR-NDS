#ifndef LIBS_GAMESPY_GP_GPIOPERATION_H
#define LIBS_GAMESPY_GP_GPIOPERATION_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiConnect.h"

typedef struct Conn_020a8938 Conn_020a8938;
typedef struct GPICallback GPICallback;
typedef struct GPIOperation GPIOperation;

typedef enum GPIOperationType {
    GPI_CONNECT = 0,
    GPI_NEW_PROFILE = 1,
    GPI_GET_INFO = 2,
    GPI_PROFILE_SEARCH = 3,
    GPI_REGISTER_UNIQUENICK = 4,
    GPI_DELETE_PROFILE = 5,
    GPI_REGISTER_CDKEY = 6
} GPIOperationType;

typedef enum GPIOperationState {
    GPI_START = 0,
    GPI_CONNECTING = 1,
    GPI_LOGIN = 2,
    GPI_REQUESTING = 3,
    GPI_WAITING = 4,
    GPI_FINISHING = 5
} GPIOperationState;

struct GPIOperation {
    /* 000 */ int type;  /* GPIOperationType */
    /* 004 */ void *data;  /* GPIConnectData, GPISearchData or NULL; freed with the operation */
    /* 008 */ GPIBool blocking;
    /* 00c */ GPICallback callback;
    /* 014 */ int state;  /* GPIOperationState */
    /* 018 */ int id;  /* 1 for connect, else nextOperationID++; sent and echoed as \id\ */
    /* 01c */ GPResult result;  /* not 0: gpiProcess reports and removes the operation */
    /* 020 */ struct GPIOperation *pnext;
};

struct Conn_020a8938 {
    u8 pad0[0x1a0];
    s32 f1a0;           /* 0x1a0 */
    u8 pad1a4[0x5b8 - 0x1a4];
    s32 f5b8;           /* 0x5b8 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02110c68[];
extern char data_02110c78[];

s32 gpiFailedOpCallback(Conn_020a8938 **conn, const GPIOperation *op);
int gpiAddOperation(u8 **p, u32 a, u32 b, GPIOperation **out, u32 c, u32 d, u32 e);
void gpiDestroyOperation(u8 *p0, u8 *p1);
void gpiRemoveOperation(u8 **p, GPIOperation *r);
BOOL gpiFindOperation(u8 **p, GPIOperation **out, s32 id);
BOOL gpiOperationsAreBlocking(u8 **p);
int gpiProcessOperation(void *p, GPIOperation *r, int a2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIOPERATION_H */
