#ifndef LIBS_GAMESPY_GP_GPICALLBACK_H
#define LIBS_GAMESPY_GP_GPICALLBACK_H

#include <nitro/types.h>
#include "base.h"

typedef struct GPGetUserNicksResponseArg GPGetUserNicksResponseArg;
typedef struct GPICallback GPICallback;
typedef struct GPICallbackData GPICallbackData;

typedef enum GPResult {
    GP_NO_ERROR = 0,
    GP_MEMORY_ERROR = 1,
    GP_PARAMETER_ERROR = 2,
    GP_NETWORK_ERROR = 3,
    GP_SERVER_ERROR = 4
} GPResult;

typedef enum GPICallbackSlot {
    GP_ERROR = 0,
    GP_RECV_BUDDY_REQUEST = 1,
    GP_RECV_BUDDY_STATUS = 2,
    GP_RECV_BUDDY_MESSAGE = 3,
    GP_RECV_BUDDY_UTM = 4,
    GP_RECV_GAME_INVITE = 5,
    GP_TRANSFER_CALLBACK = 6,
    GP_RECV_BUDDY_AUTH = 7,
    GP_RECV_BUDDY_REVOKE = 8
} GPICallbackSlot;

struct GPGetUserNicksResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ char email [51];
    /* 037 */ u8 pad_37[0x1];
    /* 038 */ int numNicks;
    /* 03c */ char **nicks;
    /* 040 */ char **uniquenicks;
};

struct GPICallback {
    /* 000 */ void (*callback)(void *connection, void *arg, void *param);
    /* 004 */ void *param;
};

struct GPICallbackData {
    /* 000 */ GPICallback callback;
    /* 008 */ void *arg;  /* response argument, freed after the call */
    /* 00c */ int type;  /* GPI_ADD_*: tells gpiCallCallback which members to free */
    /* 010 */ int operationID;  /* 0 if it belongs to no operation */
    /* 014 */ struct GPICallbackData *pnext;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02110438[];

void gpiCallErrorCallback(u8 **p, u32 a, s32 type);
int gpiAddCallback(u8 **p, GPICallback h, void *ctx, u8 *it, s32 type);
void gpiCallCallback(u8 **p, GPICallbackData *m);
int gpiProcessCallbacks(u8 **p, u32 id);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPICALLBACK_H */
