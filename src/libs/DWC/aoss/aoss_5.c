#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroWiFi/SOC/soc.h"

#pragma thumb on
s32 AOSS_SendTo(void *s, const void *buf, s32 len, s32 flags, SOCSockAddrIn *sa, u32 salen) {
    sa->len = salen;
    return SOC_SendTo(s, buf, len, flags, (const UnkStruct_SockAddr *)sa);
}

void AOSS_SetSockOpt(void) {
}

void AOSS_Socket(void) {
    ((s32 (*)())SOC_Socket)();
}

void AOSS_Bind(s32 p0, u8 *p1, s32 p2) {
    *(u8 *)p1 = p2;
    ((s32 (*)())SOC_Bind)(p0, p1, p2);
}

void AOSS_CloseSocket(void) {
    SOC_Close();
}

#pragma thumb reset

