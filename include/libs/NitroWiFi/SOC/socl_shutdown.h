#ifndef LIBS_NITROWIFI_SOC_SOCL_SHUTDOWN_H
#define LIBS_NITROWIFI_SOC_SOCL_SHUTDOWN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/SOC/socl_bind.h"

typedef struct OSThreadQueue OSThreadQueue;
typedef struct SOCLBuffer SOCLBuffer;
typedef struct SOCLCommandPipe SOCLCommandPipe;
typedef struct SOCLSendPipe SOCLSendPipe;
typedef struct SOCLSocket SOCLSocket;

struct SOCLBuffer {
    /* 000 */ s32 size;
    /* 004 */ u8 *ptr;
};

struct SOCLSendPipe {
    /* 000 */ SOCLCommandPipe pipe;
    /* 0f8 */ SOCLBuffer ring;
    /* 100 */ u16 writePos;
    /* 102 */ u16 readPos;  /* moved when the write command has ended */
    /* 104 */ OSThreadQueue waitQueue;
    /* 10c */ SOCLSocket *socket;  /* socket whose thread sends */
};

#ifdef __cplusplus
extern "C" {
#endif

s32 SOCL_Shutdown(SOCLSocket *s);
s32 SOCLi_ShutdownCallBack(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_SHUTDOWN_H */
