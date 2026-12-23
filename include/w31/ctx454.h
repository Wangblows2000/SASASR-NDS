#ifndef W31_CTX454_H
#define W31_CTX454_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct UnkCtx_02120454 {
    u32 unk0;
    u8 pad4[0x10];
    u32 unk14;
    u32 unk18;
    u8 pad1C[0x8];
    s32 state;        /* 0x24 */
    u8 pad28[0x8];
    u16 name[0x1a];   /* 0x30 */
    u32 unk64;        /* 0x64 */
    u32 unk68;        /* 0x68 */
    u8 pad6C[0x4];
    u32 unk70;
    u32 unk74;
    u32 unk78;
    u32 unk7C;
    u32 unk80;
    u32 unk84;
    u8 pad88[0x50];
    u8 unkD8[0x100];  /* 0xd8 */
    u8 unk1D8[0x4];   /* 0x1d8 */
} UnkCtx_02120454;

typedef struct {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
} UnkStruct_02120454;

extern UnkStruct_02120454 sWork_dwc_main;

#ifdef __cplusplus
}
#endif
#endif
