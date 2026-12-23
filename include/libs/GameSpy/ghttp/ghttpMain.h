#ifndef LIBS_GAMESPY_GHTTP_GHTTPMAIN_H
#define LIBS_GAMESPY_GHTTP_GHTTPMAIN_H

#include <nitro/types.h>
#include "base.h"

typedef struct GHIConnection GHIConnection;

typedef s32 GHTTPBool;

#ifdef __cplusplus
extern "C" {
#endif

extern s32 ghiThrottleBufferSize;
extern s32 ghiProxyAddress;
extern u8 ghiReferenceCount[];

void ghiHandleStatus(GHIConnection *c);
s32 ghiProcessConnection(GHIConnection *c);
void ghttpStartup(void);
void ghttpCleanup(void);
s32 ghttpGetExA(const char *url, const char *headers, const void *post, s32 postLen, void *a4, void *a5, s32 blocking, void *a7, void *a8, void *a9);
void ghttpThink(void);
void ghttpCancelRequest(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPMAIN_H */
