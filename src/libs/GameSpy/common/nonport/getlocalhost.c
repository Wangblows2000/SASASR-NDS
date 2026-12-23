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
u32 SOCL_GetHostID(void);
void SOC_U32to4U8(u32 a, u32 *out);

W33SockGlobals sStatics_nonport = {0};

W33HostEnt *getlocalhost(void) {
    sStatics_nonport.host.name = data_0210f158;
    sStatics_nonport.host.aliases = (char **)sStatics_nonport.aliases;
    sStatics_nonport.host.addrtype = 2;
    sStatics_nonport.host.length = 0;
    sStatics_nonport.host.addrList = sStatics_nonport.addrList;
    sStatics_nonport.addr = 0;
    SOC_U32to4U8(SOCL_GetHostID(), &sStatics_nonport.addr);
    if (sStatics_nonport.addr == 0) {
        return NULL;
    }
    sStatics_nonport.addrList[0] = (u8 *)&sStatics_nonport.addr;
    sStatics_nonport.host.length = 4;
    sStatics_nonport.addrList[1] = NULL;
    return &sStatics_nonport.host;
}

#pragma thumb reset
