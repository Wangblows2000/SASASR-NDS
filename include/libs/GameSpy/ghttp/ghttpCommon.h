#ifndef LIBS_GAMESPY_GHTTP_GHTTPCOMMON_H
#define LIBS_GAMESPY_GHTTP_GHTTPCOMMON_H

#include <nitro/types.h>
#include "base.h"

typedef struct GHIConnection GHIConnection;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 ghiThrottleTimeDelay[];
extern char data_0210f6d4[];
extern char data_0210f72c[];

void ghiCreateLock(void);
void ghiFreeLock(void);
void ghiLock(void);
void ghiUnlock(void);
BOOL ghiDecryptReceivedData(GHIConnection *c);
s32 ghiDoReceive(GHIConnection *o, u8 *buf, s32 *len);
s32 ghiDoSend(GHIConnection *c, const char *data, s32 len);
s32 ghiTrySendThenBuffer(GHIConnection *c, const char *data, s32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPCOMMON_H */
