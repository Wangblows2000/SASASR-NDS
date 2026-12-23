#ifndef W24_MOD_H
#define W24_MOD_H
/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */
#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u8 *ctx;
} W24Mod;

extern W24Mod sAuth_dwc_auth;

#define W24_CTX (sAuth_dwc_auth.ctx)
#define W24_U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define W24_S32(p, o) (*(s32 *)((u8 *)(p) + (o)))

#ifdef __cplusplus
}
#endif

#endif
