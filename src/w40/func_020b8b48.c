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
extern char data_02121cd4[0x101];
u32 func_020b856c(const char *name);
void func_020d5174(void *dst, s32 v, u32 n);
void func_020dac84(char *dst, const char *src, u32 n);

#pragma thumb on

UnkStruct_HostEnt *func_020b8b48(const char *name) {
    u32 addr = func_020b856c(name);

    if (addr == 0) {
        return NULL;
    }
    func_020d5174(data_02121cd4, 0, 0x101);
    func_020dac84(data_02121cd4, name, 0x101);
    data_02121c4c.host.name = data_02121cd4;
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
