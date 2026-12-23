#ifndef W31_CTX43C_H
#define W31_CTX43C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct UnkCtx_0212043c {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    s32 count;      /* 0x14 */
    u8 *items;      /* 0x18, 12-byte entries */
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
} UnkCtx_0212043c;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    UnkCtx_0212043c *ctx; /* 0x0c */
} UnkStruct_0212043c;

extern UnkStruct_0212043c sWork_dwc_friend;

#ifdef __cplusplus
}
#endif
#endif
