// bss: 0x02121c4c-0x02121c7c
#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/std/std_string.h"
#include "libs/NitroWiFi/SOC/socl_resolve.h"

#define W40_SWAP16(x) ((u16)(((u8)((x) >> 8)) | (((x) << 8) & 0xff00)))
#define W40_SWAP32(x) ((u32)(((u8)((x) >> 24)) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000)))

UnkStruct_02121c4c data_02121c4c = {0};

#pragma thumb on

HOSTENT *SOC_GetHostByName(const char *name) {
    u32 addr = SOCL_Resolve((void *)name);

    if (addr == 0) {
        return NULL;
    }
    MI_CpuFill8(sHostName_soc, 0, 0x101);
    STD_CopyLString(sHostName_soc, name, 0x101);
    data_02121c4c.host.name = sHostName_soc;
    data_02121c4c.host.aliases = NULL;
    data_02121c4c.host.addrtype = 2;
    data_02121c4c.host.length = 4;
    data_02121c4c.host.addrList = data_02121c4c.addrList;
    data_02121c4c.addrList[0] = (u8 *)&data_02121c4c.addr;
    data_02121c4c.addrList[1] = NULL;
    data_02121c4c.addr = W40_SWAP32(addr);
    return &data_02121c4c.host;
}

#pragma thumb reset
