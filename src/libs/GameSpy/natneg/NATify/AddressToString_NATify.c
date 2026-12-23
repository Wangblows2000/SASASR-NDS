#include <nitro/types.h>

#pragma thumb on

extern s32 sStatics_NATify[];
extern char sAddressStrings_NATify[2][0x16];
extern char data_02111738[];
extern char data_02111740[];
extern char data_02111744[];
char *SOC_InetNtoA(u32);
int OS_SPrintf(char *, const char *, ...);

char *AddressToString_NATify(u32 addr, u16 port, char *buf) {
    if (buf == NULL) {
        sStatics_NATify[7] ^= 1;
        buf = sAddressStrings_NATify[sStatics_NATify[7]];
    }
    if (addr != 0) {
        if (port != 0) {
            OS_SPrintf(buf, data_02111738, SOC_InetNtoA(addr), port);
        } else {
            OS_SPrintf(buf, data_02111740, SOC_InetNtoA(addr));
        }
    } else if (port != 0) {
        OS_SPrintf(buf, data_02111744, port);
    } else {
        buf[0] = 0;
    }
    return buf;
}

#pragma thumb reset
