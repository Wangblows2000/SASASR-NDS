#ifndef W44_GEBUF_H
#define W44_GEBUF_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* geometry command buffer state at data_02126368 */
typedef struct {
    u32 count;
    u32 data[0xc0];
} W44GeBuf;

typedef struct {
    W44GeBuf *buf;
    volatile u32 dmaBusy;
    u32 useAsync;
} W44GeState;

extern W44GeState data_02126368;

void func_020c6050(void);
void func_020c6088(void);
void func_020c6124(u32 op, const u32 *params, u32 n);

#ifdef __cplusplus
}
#endif

#endif
