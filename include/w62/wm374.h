#ifndef W62_WM374_H
#define W62_WM374_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 mac[6];
    u8 f6;
} W62Peer;

/* view of *sWork_util_usb_search (see include/w29/wm374.h) */
typedef struct {
    u8 pad0[0xf00];
    u8 ff00[0x400];          /* 0xf00 */
    W62Peer peer[0x10];      /* 0x1300 */
    void (*cb)(s32 a);       /* 0x1370 */
    u8 pad1374[0x1b88 - 0x1374];
    u64 f1b88;               /* 0x1b88 */
    u32 f1b90;
    u8 f1b94;
    u8 f1b95;
    u8 f1b96;
} W62Wm374;

extern W62Wm374 *sWork_util_usb_search;

typedef struct {
    u8 pad0[4];
    u8 mac[6];
    u8 pada[2];
    u8 fc[8];
    u8 pad14;
    u8 f15;
} W62Bss;

typedef struct {
    u8 pad0[0xe];
    u16 count;
    W62Bss *bss[0x10];
} W62ScanMsg;

void DC_InvalidateRange(void *p, u32 n);
s32 memcmp(const void *a, const void *b, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#ifdef __cplusplus
}
#endif
#endif
