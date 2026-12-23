#ifndef LIBS_GAMESPY_COMMON_GSSHA1_H
#define LIBS_GAMESPY_COMMON_GSSHA1_H

#include <nitro/types.h>
#include "base.h"

typedef struct GSSHA1Context GSSHA1Context;
typedef struct UnkSha1K_0209dae4 UnkSha1K_0209dae4;

struct GSSHA1Context {
    /* 000 */ u32 Intermediate_Hash[5];
    /* 014 */ u32 Length_Low;  /* bits */
    /* 018 */ u32 Length_High;
    /* 01c */ s16 Message_Block_Index;
    /* 01e */ u8 Message_Block[64];
    /* 05e */ u8 pad_5e[0x2];
    /* 060 */ s32 Computed;  /* digest finished */
    /* 064 */ s32 Corrupted;  /* error code */
};

struct UnkSha1K_0209dae4 {
    u32 k[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkSha1K_0209dae4 sRoundConstants_gsSHA1;

s32 GSSHA1Reset(u8 *p0);
s32 GSSHA1Result(GSSHA1Context *ctx, u8 *digest);
s32 GSSHA1Input(GSSHA1Context *ctx, const u8 *msg, u32 len);
void GSSHA1ProcessMessageBlock(GSSHA1Context *ctx);
void GSSHA1PadMessage(GSSHA1Context *ctx);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_GSSHA1_H */
