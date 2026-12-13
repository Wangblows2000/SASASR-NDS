#ifndef W189_SBUF_H
#define W189_SBUF_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* bounded output buffer used by the formatter */
typedef struct SBuf_w189 {
    u32 rem;
    char *p;
} SBuf_w189;

/* bitmap-tracked block pool */
typedef struct BlkPool_w189 {
    u32 total;   /* 0x00 */
    u8 *base;    /* 0x04 */
    s32 used;    /* 0x08 */
    s32 count;   /* 0x0c */
    u32 *bits;   /* 0x10 */
    s32 last;    /* 0x14 */
} BlkPool_w189;

#ifdef __cplusplus
}
#endif
#endif
