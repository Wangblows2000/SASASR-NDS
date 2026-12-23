#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroWiFi/SOC/soc.h"

#pragma thumb on
s32 AOSS_RecvFrom(void *s, void *buf, s32 len, s32 flags, SOCSockAddrIn *sa, u32 *salen) {
    sa->len = *salen;
    return SOC_RecvFrom(s, buf, len, flags, sa);
}
#pragma thumb reset
