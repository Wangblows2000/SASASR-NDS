#ifndef LIBS_GAMESPY_GHTTP_GHTTPCONNECTION_H
#define LIBS_GAMESPY_GHTTP_GHTTPCONNECTION_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/ghttp/types.h"

typedef struct GHIConnection GHIConnection;
typedef struct GHIConnectionTable GHIConnectionTable;
typedef struct W34GReq W34GReq;

struct W34GReq {
    s32 inUse;          /* 0x00 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210f740[];
extern char data_0210f758[];
extern char data_0210f780[];
extern GHIConnectionTable sGhiConnectionTable;

s32 ghiFindFreeSlot(void);
GHIConnection *ghiNewConnection(void);
BOOL ghiFreeConnection(GHIConnection *c);
GHIConnection *ghiRequestToConnection(s32 id);
void ghiEnumConnections(void (*fn)(W34GReq *));
void ghiRedirectConnection(GHIConnection *c);
void ghiCleanupConnections(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPCONNECTION_H */
