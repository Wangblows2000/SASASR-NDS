#ifndef W68_DWC68_H
#define W68_DWC68_H

#include <nitro/types.h>
#include <w39/dwcctx.h>

#ifdef __cplusplus
extern "C" {
#endif

/* same object as W39Ctx (data_02121b7c.ctx), with the 0x1240.. area named */
typedef struct {
    u8 pad0[0x600];
    u8 f600[0x1240 - 0x600];
    u8 key[0x50];
    u8 keytype;   /* 0x1290 */
    u8 keylen;    /* 0x1291 */
    u8 pad1292[2];
    u8 alarm[0x12c0 - 0x1294];
    u32 f12c0;
    u32 f12c4;
    u32 f12c8;
    u32 f12cc;
    void (*cb)(void *arg);
    u32 f12d4;
    u16 f12d8;
    u16 f12da;
    u8 f12dc;
    u8 f12dd;
    u8 state;
    u8 f12df;
    u8 f12e0[0xc0];
    u8 f13a0[0x22a0 - 0x13a0];
    void *f22a0;
    u16 f22a4;
    u16 f22a6;
    u16 f22a8;
    u8 bssid[6];  /* 0x22aa */
    u16 f22b0;
    u16 ssidlen;  /* 0x22b2 */
    u8 ssid[0x20]; /* 0x22b4 */
    u8 pad22d4[0x22e4 - 0x22d4];
    u32 f22e4;
    u16 f22e8;
    u16 f22ea;
} W68Ctx;

typedef struct {
    u8 type;
    u8 len;
    u8 data[0x50];
} W68Key;

#ifdef __cplusplus
}
#endif

#endif
