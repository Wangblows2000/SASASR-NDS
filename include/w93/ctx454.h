#ifndef W93_CTX454_H
#define W93_CTX454_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* typed view of the context in include/w31/ctx454.h (sWork_dwc_main.p) */
typedef void (*UnkCb93_02120454)(s32 err, BOOL a, BOOL b, u8 id, s32 c, u32 arg);

typedef struct UnkCtx93_02120454 {
    u32 unk0;           /* 0x000 */
    u8 pad4[0x18];
    u8 unk1C[8];        /* 0x01c */
    s32 state;          /* 0x024 */
    u8 pad28[5];
    u8 unk2D;           /* 0x02d */
    u8 pad2E[0x5a];
    UnkCb93_02120454 cb; /* 0x088 */
    u32 cbArg;          /* 0x08c */
    u8 pad90[8];
    u32 unk98;          /* 0x098 */
    u8 pad9C[0x360 - 0x9c];
    void *unk360;       /* 0x360 */
    u8 unk364;          /* 0x364 */
    u8 unk365;          /* 0x365 */
    u8 unk366;          /* 0x366 */
    u8 pad367[5];
    u32 unk36C;         /* 0x36c */
    u8 pad370[0x24];
    u32 unk394;         /* 0x394 */
    u32 unk398;         /* 0x398 */
    u8 unk39C;          /* 0x39c */
    u8 pad39D[0x96c - 0x39d];
    u32 unk96C;         /* 0x96c */
    u8 pad970[0x9c8 - 0x970];
    u32 unk9C8;         /* 0x9c8 */
    u8 pad9CC[0xa28 - 0x9cc];
    u8 unkA28;          /* 0xa28 */
    u8 padA29[0xab8 - 0xa29];
    u64 unkAB8;         /* 0xab8 */
    u8 padAC0[0xadc - 0xac0];
    u32 unkADC;         /* 0xadc */
    u8 padAE0[0x10];
    u64 unkAF0;         /* 0xaf0 */
    u8 padAF8[0xb14 - 0xaf8];
    u32 unkB14;         /* 0xb14 */
} UnkCtx93_02120454;

typedef struct {
    u32 unk0;
    UnkCtx93_02120454 *p; /* 0x04 */
} UnkStruct93_02120454;

extern UnkStruct93_02120454 sWork_dwc_main;

#ifdef __cplusplus
}
#endif
#endif
