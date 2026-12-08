// bss: 0x02120d60-0x02120db8
#include <nitro/types.h>

#pragma thumb on

typedef struct W33HostEnt {
    char *name;         /* 0x00 */
    char **aliases;     /* 0x04 */
    s16 addrtype;       /* 0x08 */
    s16 length;         /* 0x0a */
    u8 **addrList;      /* 0x0c */
} W33HostEnt;

typedef struct W33SockGlobals {
    void *aliases[1];   /* 0x00 */
    s32 err;            /* 0x04 */
    void *alloc;        /* 0x08 */
    u8 pad0C[0x18 - 0x0c];
    W33HostEnt host;    /* 0x18 */
    u8 pad28[0x3c - 0x28];
    u32 addr;           /* 0x3c */
    u8 pad40[0x50 - 0x40];
    u8 *addrList[2];    /* 0x50 */
} W33SockGlobals;

extern char data_0210f158[];
u32 func_020b8658(void);
void func_020b8ec8(u32 a, u32 *out);

W33SockGlobals data_02120d60 = {0};

W33HostEnt *func_0209bff0(void) {
    data_02120d60.host.name = data_0210f158;
    data_02120d60.host.aliases = (char **)data_02120d60.aliases;
    data_02120d60.host.addrtype = 2;
    data_02120d60.host.length = 0;
    data_02120d60.host.addrList = data_02120d60.addrList;
    data_02120d60.addr = 0;
    func_020b8ec8(func_020b8658(), &data_02120d60.addr);
    if (data_02120d60.addr == 0) {
        return NULL;
    }
    data_02120d60.addrList[0] = (u8 *)&data_02120d60.addr;
    data_02120d60.host.length = 4;
    data_02120d60.addrList[1] = NULL;
    return &data_02120d60.host;
}

#pragma thumb reset
