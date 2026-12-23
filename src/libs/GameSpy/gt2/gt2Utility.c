#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct UnkHost_020af1f8 UnkHost_020af1f8;

struct UnkHost_020af1f8 {
    u8 pad0[0xc];
    u32 **addrList;
};

#pragma thumb on

char *gt2AddressToString(u32 addr, u16 port, char *buf) {
    if (buf == NULL) {
        sAddressStringIndex_gt2Utility ^= 1;
        buf = sAddressStrings_gt2Utility[sAddressStringIndex_gt2Utility];
    }
    if (addr != 0) {
        if (port != 0) {
            OS_SPrintf(buf, data_02111724, ((char * (*)(u32))SOC_InetNtoA)(addr), port);
        } else {
            OS_SPrintf(buf, data_0211172c, ((char * (*)(u32))SOC_InetNtoA)(addr));
        }
    } else if (port != 0) {
        OS_SPrintf(buf, data_02111730, port);
    } else {
        buf[0] = 0;
    }
    return buf;
}

#define IS_DIGIT(c) ((u32)(c) >= 0x80 ? 0 : (__ctype_mapC[(c)] & 8))

BOOL gt2StringToAddress(const char *str, u32 *outAddr, u16 *outPort) {
    char buf[0x104];
    u32 addr = 0;
    const char *colon;
    const char *p;
    u16 port;
    s32 val;
    s32 n;
    UnkHost_020af1f8 *he;

    if (str == NULL || str[0] == 0) {
        addr = 0;
        port = 0;
    } else {
        colon = strchr(str, ':');
        if (colon == NULL) {
            port = 0;
        } else {
            if (colon == str) {
                str = NULL;
            } else {
                n = colon - str;
                memcpy(buf, str, n);
                buf[n] = 0;
                str = buf;
            }
            for (p = colon + 1; *p != 0; p++) {
                if (!IS_DIGIT(*p)) {
                    return FALSE;
                }
            }
            val = ((s32 (*)(const char *))atoi)(colon + 1);
            if (val < 0 || val > 0xffff) {
                return FALSE;
            }
            port = val;
        }
        if (str != NULL) {
            addr = inet_addr(str);
            if (addr == -1) {
                he = (UnkHost_020af1f8 *)SOC_GetHostByName(str);
                if (he == NULL) {
                    return FALSE;
                }
                addr = **he->addrList;
            }
        }
    }
    if (outAddr != NULL) {
        *outAddr = addr;
    }
    if (outPort != NULL) {
        *outPort = port;
    }
    return TRUE;
}

void gti2MessageCheck(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (t0 == 0) {
        *(u32 *)p0 = (u32)data_02111734;
        *(u32 *)p1 = 0;
        return;
    }
    s32 t1 = *(u32 *)p1;
    if (t1 == -1) {
        s32 t2 = ((s32 (*)())strlen)(t0, t1, t0);
        *(u32 *)p1 = (t2 + 0x1);
    }
}

#pragma thumb reset

