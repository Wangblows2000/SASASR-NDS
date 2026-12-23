// bss: 0x02121c4c-0x02121c7c
#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    char *name;
    char **aliases;
    s16 addrtype;
    s16 length;
    u8 **addrList;
} UnkStruct_HostEnt;

typedef struct {
    u32 addr;
    u8 pad[0x14];
    u8 *addrList[2];
    UnkStruct_HostEnt host;
} UnkStruct_02121c4c;

UnkStruct_02121c4c data_02121c4c = {0};
extern char sHostName_soc[0x101];
u32 SOCL_Resolve(const char *name);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void STD_CopyLString(char *dst, const char *src, u32 n);

#pragma thumb on

UnkStruct_HostEnt *SOC_GetHostByName(const char *name) {
    u32 addr = SOCL_Resolve(name);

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
