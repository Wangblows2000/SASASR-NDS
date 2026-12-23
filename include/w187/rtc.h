#ifndef W187_RTC_H
#define W187_RTC_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u16 init;
    u16 pad2;
    u32 busy;   /* 0x04 */
    u32 x8;     /* 0x08 callback */
    u32 xc;     /* 0x0c */
    u32 x10;    /* 0x10 */
    u32 x14;    /* 0x14 */
    u32 x18;    /* 0x18 command */
    u32 x1c;    /* 0x1c */
    u32 x20;    /* 0x20 */
    u32 x24;    /* 0x24 result */
} W187Rtc;

extern W187Rtc sInitialized_rtc_external;
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);

#ifdef __cplusplus
}
#endif
#endif
