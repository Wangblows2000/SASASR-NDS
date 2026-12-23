#ifndef W24_MOD2_H
#define W24_MOD2_H
/* Second module (0x02072dd8..): sNetcheck_dwc_netcheck = { 0x1c50-byte session object,
 * 0x11f4-byte context, ... }. Context holds the allocator config at +0x1108. */
#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void *(*W24AllocFn)(u32 a, u32 size);
typedef void (*W24FreeFn)(u32 a, void *p, u32 c);

typedef struct {
    W24AllocFn alloc;
    W24FreeFn free;
    u32 f8;
} W24Cfg;

typedef struct {
    u8 *obj;
    u8 *ctx;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
} W24Mod2;

extern W24Mod2 sNetcheck_dwc_netcheck;

#ifdef __cplusplus
}
#endif

#endif
