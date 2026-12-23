#ifndef W62_WCFG_H
#define W62_WCFG_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* wifi connection settings at *sWork_util_config + 0x400 */
typedef struct {
    u8 f0[0x40];
    u8 ssid[0x20];       /* 0x40 */
    u8 f60[0x20];        /* 0x60 */
    u8 key[4][0x10];     /* 0x80 */
    u8 padc0[0xd1 - 0xc0];
    u8 fd1[5];
    u8 fd6[5];
    u8 fdb[5];
    u8 fe0[5];
    u8 pade5;
    u8 mode : 2;         /* 0xe6 */
    u8 type : 6;
    u8 fe7;
    u8 pade8[0xf0 - 0xe8];
    u8 ff0[4];
    u8 padf4;
    u8 ff5;
    u8 ff6;
} W62WifiSet;

typedef struct {
    u8 pad0[0x400];
    W62WifiSet s;        /* 0x400 */
} W62WifiWork;

extern W62WifiWork *sWork_util_config;

void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWCUtilConfig_Save(void);

#ifdef __cplusplus
}
#endif
#endif
