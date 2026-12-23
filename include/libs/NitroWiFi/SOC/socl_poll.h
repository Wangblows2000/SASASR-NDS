#ifndef LIBS_NITROWIFI_SOC_SOCL_POLL_H
#define LIBS_NITROWIFI_SOC_SOCL_POLL_H

#include <nitro/types.h>
#include "base.h"

typedef struct SOCLSocket SOCLSocket;


#ifdef __cplusplus
extern "C" {
#endif

s32 SOCL_GetStatus(SOCLSocket *s);
s32 SOCLi_GetReadBufferOccpiedSize(SOCLSocket *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_POLL_H */
