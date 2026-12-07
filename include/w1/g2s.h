#ifndef W1_G2S_H
#define W1_G2S_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Sub-engine display registers (inline helpers in the style of the SDK headers). */
#define W1_REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define W1_REG_DB_BG2CNT (*(vu16 *)0x0400100c)

static inline u32 W1_GXS_GetVisiblePlane(void) {
    return (W1_REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void W1_GXS_SetVisiblePlane(u32 plane) {
    W1_REG_DB_DISPCNT = (W1_REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

#ifdef __cplusplus
}
#endif
#endif
