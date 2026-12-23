#ifndef W33_DWC33_H
#define W33_DWC33_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */
typedef struct W33Ent {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 unk16;
    u8 unk17;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
} W33Ent;

typedef void (*W33Cb)(s32, s32, u32);

typedef struct W33Obj {
    u8 pad0[0x10];
    u32 unk10;          /* 0x10 */
    u8 unk14;           /* 0x14 */
    u8 unk15;           /* 0x15 */
    u8 pad16[0x1c - 0x16];
    u32 unk1C;          /* 0x1c */
    u8 pad20[0x2c - 0x20];
    s32 unk2C;          /* 0x2c */
    u8 pad30[4];
    W33Cb unk34;        /* 0x34 */
    u32 unk38;          /* 0x38 */
    u8 pad3C[0x48 - 0x3c];
    u32 unk48;          /* 0x48 */
    u8 pad4C[4];
    s32 count;          /* 0x50 */
    W33Ent tab[32];     /* 0x54 */
    u8 pad554[0x7d4 - 0x554];
    u32 unk7D4;         /* 0x7d4 */
} W33Obj;

#ifdef __cplusplus
}
#endif
#endif
