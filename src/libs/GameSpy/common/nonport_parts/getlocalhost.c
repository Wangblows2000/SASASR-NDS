// bss: 0x02120d60-0x02120db8
#include <nitro/types.h>
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/NitroWiFi/SOC/socl_resolve.h"

#pragma thumb on

NonportStatics sStatics_nonport = {0};

HOSTENT *getlocalhost(void) {
    sStatics_nonport.localhost.name = data_0210f158;
    sStatics_nonport.localhost.aliases = (char **)sStatics_nonport.aliases;
    sStatics_nonport.localhost.addrtype = 2;
    sStatics_nonport.localhost.length = 0;
    sStatics_nonport.localhost.addrList = sStatics_nonport.addrList;
    sStatics_nonport.localIp = 0;
    SOC_U32to4U8((s32)SOCL_GetHostID(), (u8 *)&sStatics_nonport.localIp);
    if (sStatics_nonport.localIp == 0) {
        return NULL;
    }
    sStatics_nonport.addrList[0] = (u8 *)&sStatics_nonport.localIp;
    sStatics_nonport.localhost.length = 4;
    sStatics_nonport.addrList[1] = NULL;
    return &sStatics_nonport.localhost;
}

#pragma thumb reset
