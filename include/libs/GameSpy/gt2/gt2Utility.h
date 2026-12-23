#ifndef LIBS_GAMESPY_GT2_GT2UTILITY_H
#define LIBS_GAMESPY_GT2_GT2UTILITY_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern char data_02111724[];
extern char data_0211172c[];
extern char data_02111730[];
extern u8 data_02111734[];
extern s32 sAddressStringIndex_gt2Utility;
extern char sAddressStrings_gt2Utility[2][22];

char *gt2AddressToString(u32 addr, u16 port, char *buf);
BOOL gt2StringToAddress(const char *str, u32 *outAddr, u16 *outPort);
void gti2MessageCheck(u8 *p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2UTILITY_H */
