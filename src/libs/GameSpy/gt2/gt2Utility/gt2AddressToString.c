#include <nitro/types.h>

#pragma thumb on

extern s32 sAddressStringIndex_gt2Utility;
extern char sAddressStrings_gt2Utility[2][0x16];
extern char data_02111724[];
extern char data_0211172c[];
extern char data_02111730[];
char *SOC_InetNtoA(u32);
int OS_SPrintf(char *, const char *, ...);

char *gt2AddressToString(u32 addr, u16 port, char *buf) {
    if (buf == NULL) {
        sAddressStringIndex_gt2Utility ^= 1;
        buf = sAddressStrings_gt2Utility[sAddressStringIndex_gt2Utility];
    }
    if (addr != 0) {
        if (port != 0) {
            OS_SPrintf(buf, data_02111724, SOC_InetNtoA(addr), port);
        } else {
            OS_SPrintf(buf, data_0211172c, SOC_InetNtoA(addr));
        }
    } else if (port != 0) {
        OS_SPrintf(buf, data_02111730, port);
    } else {
        buf[0] = 0;
    }
    return buf;
}

#pragma thumb reset
