#ifndef W49_TICK_H
#define W49_TICK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    u32 f0;           /* 0x00 */
    BOOL needReset;   /* 0x04 */
    u64 tick;         /* 0x08 */
} W49TickInfo;
extern W49TickInfo data_02129a48;
#ifdef __cplusplus
}
#endif
#endif
