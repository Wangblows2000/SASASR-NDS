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
    void (*cb)(s32, s32, u32); /* 0x14 */
    u32 unk18;
    u32 unk1C;
    u8 pad20[0x10];
    u32 unk30;
    u64 tick;      /* 0x34 */
    u8 unk3C[0xc]; /* 0x3c */
    u8 unk48[0x100]; /* 0x48 */
    u8 unk148[0x118]; /* 0x148 */
} UnkCtx_02120450;

extern UnkCtx_02120450 *spLoginControl_dwc_login;

#ifdef __cplusplus
}
#endif
#endif
