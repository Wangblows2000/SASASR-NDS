#ifndef W46_CARDROM_H
#define W46_CARDROM_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    void (*copy)(u32 ch, u32 src, u32 dst, u32 len);
    void (*stop)(u32 ch);
} UnkDmaOps_020ca17c;

/* card ROM read request */
typedef struct {
    u32 pad0;
    void (*cb)(u32 arg); /* 0x04 */
    u32 arg;             /* 0x08 */
    u32 src;             /* 0x0c */
    u32 dst;             /* 0x10 */
    u32 len;             /* 0x14 */
} UnkRomReq_020ca17c;

typedef struct {
    u32 src;   /* 0x00 */
    u32 dst;   /* 0x04 */
    u32 dmaCh; /* 0x08 */
    UnkDmaOps_020ca17c *dma; /* 0x0c */
} UnkRom_02128e40;

typedef struct {
    u32 pad0[2];
    UnkRomReq_020ca17c *req; /* 0x08 */
} UnkRom_02128f80;

extern UnkRom_02128e40 data_02128e40;
extern UnkRom_02128f80 sRomStat_card_rom;

#ifdef __cplusplus
}
#endif

#endif
