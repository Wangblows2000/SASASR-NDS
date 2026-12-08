#ifndef W31_CTX450_H
#define W31_CTX450_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct UnkCtx_02120450 {
    u32 *unk0;
    s32 state;     /* 0x04 */
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u8 pad20[0x10];
    u32 unk30;
    u64 tick;      /* 0x34 */
} UnkCtx_02120450;

extern UnkCtx_02120450 *data_02120450;

#ifdef __cplusplus
}
#endif
#endif
