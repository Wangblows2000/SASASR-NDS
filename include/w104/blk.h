#ifndef W104_BLK_H
#define W104_BLK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 9-byte command header (copied into node->data) */
typedef struct UnkHdr_020dd104 {
    u32 type : 4;
    u32 hi : 4;
    u32 flag : 24;
    u32 val;
    u8 lo;
} UnkHdr_020dd104;

typedef struct UnkNode_020dd104 {
    struct UnkNode_020dd104 *next; /* 0x00 */
    u32 kind;                      /* 0x04 */
    u8 pad08[0x10];
    u8 data[9];                    /* 0x18 */
    u8 size;                       /* 0x21 */
} UnkNode_020dd104;

typedef struct UnkEnt_020dd104 {
    u32 type : 4;
    u32 rest : 28;
    u32 val;
    u32 pad;
} UnkEnt_020dd104;

void func_020d5208(const void *src, void *dst, u32 n);
void func_020dc868(void *q, void *node, u16 mask, void *cb);
void func_020dc988(void *q, u32 a, u32 b);
u32 func_020dc30c(void *q, u32 a, u32 b, u32 c);
void func_020dce14(void);

#ifdef __cplusplus
}
#endif
#endif
