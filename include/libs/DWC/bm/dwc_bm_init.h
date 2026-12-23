#ifndef LIBS_DWC_BM_DWC_BM_INIT_H
#define LIBS_DWC_BM_DWC_BM_INIT_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCApPage DWCApPage;
typedef struct DWCBackupWork DWCBackupWork;

struct DWCApPage {
    /* 000 */ u8 unk_0[0x40];
    /* 040 */ u8 ssid[32];
    /* 060 */ u8 unk_60[0x60];  /* second SSID and WEP keys, see seg28 */
    /* 0c0 */ u8 ipAddress[4];  /* 0.0.0.0 = automatic */
    /* 0c4 */ u8 gateway[4];
    /* 0c8 */ u8 dns1[4];  /* 0.0.0.0 = automatic */
    /* 0cc */ u8 dns2[4];
    /* 0d0 */ u8 netmaskBits;  /* 0..32 */
    /* 0d1 */ u8 unk_d1[0x16];
    /* 0e7 */ u8 type;  /* 0..2 used, ff not used */
    /* 0e8 */ u8 unk_e8[7];
    /* 0ef */ u8 usedMask;  /* pages 0 and 1: bit n = access point n is set */
    /* 0f0 */ u8 wifi[14];  /* pages 0 and 1: packed DWCWiFiInfo */
    /* 0fe */ u16 crc;  /* CRC16 (a001h) of the first feh bytes */
};

struct DWCBackupWork {
    /* 000 */ DWCApPage pages[4];  /* 0..2 access points, 3 fourth page (AOSS or other data) */
    /* 400 */ u8 verify[0x100];  /* read back buffer */
    /* 500 */ u8 crcTable[0x200];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kZeroAddress_dwc_bm_init[];

s32 DWC_BM_Init(DWCBackupWork *p);
BOOL checkAp(u8 *c);
s32 init_dwc_bm_init(u8 *buf);
void initPage(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BM_DWC_BM_INIT_H */
