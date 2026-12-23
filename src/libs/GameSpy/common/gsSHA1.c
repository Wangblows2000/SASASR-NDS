#include <nitro/types.h>
#include "libs/GameSpy/common/gsSHA1.h"
#include "game/Menu/ScriptSystem.h"

#pragma thumb on

s32 GSSHA1Reset(u8 *p0) {
    if ((s32)p0 == 0) {
        return 1;
    }
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u16 *)((u8 *)p0 + 0x1c) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
    *(u32 *)((u8 *)p0 + 0x60) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0xc3d2e1f0;
    *(u32 *)((u8 *)p0 + 0x64) = 0;
    return 0;
}

s32 GSSHA1Result(GSSHA1Context *ctx, u8 *digest) {
    s32 i;
    if (ctx == 0 || digest == 0) {
        return 1;
    }
    if (ctx->Corrupted != 0) {
        return ctx->Corrupted;
    }
    if (ctx->Computed == 0) {
        GSSHA1PadMessage(ctx);
        for (i = 0; i < 64; i++) {
            ctx->Message_Block[i] = 0;
        }
        ctx->Length_Low = 0;
        ctx->Length_High = 0;
        ctx->Computed = 1;
    }
    for (i = 0; i < 20; i++) {
        digest[i] = ctx->Intermediate_Hash[i >> 2] >> ((3 - (i & 3)) * 8);
    }
    return 0;
}

s32 GSSHA1Input(GSSHA1Context *ctx, const u8 *msg, u32 len) {
    if (len == 0) {
        return 0;
    }
    if (ctx == 0 || msg == 0) {
        return 1;
    }
    if (ctx->Computed != 0) {
        ctx->Corrupted = 3;
        return 3;
    }
    if (ctx->Corrupted != 0) {
        return ctx->Corrupted;
    }
    while (len-- && ctx->Corrupted == 0) {
        ctx->Message_Block[ctx->Message_Block_Index++] = *msg & 0xff;
        ctx->Length_Low += 8;
        if (ctx->Length_Low == 0) {
            ctx->Length_High++;
            if (ctx->Length_High == 0) {
                ctx->Corrupted = 1;
            }
        }
        if (ctx->Message_Block_Index == 64) {
            GSSHA1ProcessMessageBlock(ctx);
        }
        msg++;
    }
    return 0;
}

#define ROL(n, x) (((x) << (n)) | ((x) >> (32 - (n))))

void GSSHA1ProcessMessageBlock(GSSHA1Context *ctx) {
    UnkSha1K_0209dae4 K = sRoundConstants_gsSHA1;
    u32 W[80];
    s32 t;
    u32 temp;
    u32 A, B, C, D, E;

    for (t = 0; t < 16; t++) {
        W[(u32)t] = ctx->Message_Block[t * 4] << 24;
        W[(u32)t] |= ctx->Message_Block[t * 4 + 1] << 16;
        W[(u32)t] |= ctx->Message_Block[t * 4 + 2] << 8;
        W[(u32)t] |= ctx->Message_Block[t * 4 + 3];
    }
    for (t = 16; t < 80; t++) {
        W[t] = ROL(1, W[t - 3] ^ W[t - 8] ^ W[t - 14] ^ W[t - 16]);
    }
    A = ctx->Intermediate_Hash[0];
    B = ctx->Intermediate_Hash[1];
    C = ctx->Intermediate_Hash[2];
    D = ctx->Intermediate_Hash[3];
    E = ctx->Intermediate_Hash[4];
    for (t = 0; t < 20; t++) {
        temp = ROL(5, A) + ((B & C) | (~B & D)) + E + W[t] + K.k[0];
        E = D;
        D = C;
        C = ROL(30, B);
        B = A;
        A = temp;
    }
    for (t = 20; t < 40; t++) {
        temp = ROL(5, A) + (B ^ C ^ D) + E + W[t] + K.k[1];
        E = D;
        D = C;
        C = ROL(30, B);
        B = A;
        A = temp;
    }
    for (t = 40; t < 60; t++) {
        temp = ROL(5, A) + ((B & C) | (B & D) | (C & D)) + E + W[t] + K.k[2];
        E = D;
        D = C;
        C = ROL(30, B);
        B = A;
        A = temp;
    }
    for (t = 60; t < 80; t++) {
        temp = ROL(5, A) + (B ^ C ^ D) + E + W[t] + K.k[3];
        E = D;
        D = C;
        C = ROL(30, B);
        B = A;
        A = temp;
    }
    ctx->Intermediate_Hash[0] += A;
    ctx->Intermediate_Hash[1] += B;
    ctx->Intermediate_Hash[2] += C;
    ctx->Intermediate_Hash[3] += D;
    ctx->Intermediate_Hash[4] += E;
    ctx->Message_Block_Index = 0;
}

void GSSHA1PadMessage(GSSHA1Context *ctx) {
    if (ctx->Message_Block_Index > 55) {
        ctx->Message_Block[ctx->Message_Block_Index++] = 0x80;
        while (ctx->Message_Block_Index < 64) {
            ctx->Message_Block[ctx->Message_Block_Index++] = 0;
        }
        GSSHA1ProcessMessageBlock(ctx);
        while (ctx->Message_Block_Index < 56) {
            ctx->Message_Block[ctx->Message_Block_Index++] = 0;
        }
    } else {
        ctx->Message_Block[ctx->Message_Block_Index++] = 0x80;
        while (ctx->Message_Block_Index < 56) {
            ctx->Message_Block[ctx->Message_Block_Index++] = 0;
        }
    }
    ctx->Message_Block[56] = ctx->Length_High >> 24;
    ctx->Message_Block[57] = ctx->Length_High >> 16;
    ctx->Message_Block[58] = ctx->Length_High >> 8;
    ctx->Message_Block[59] = ctx->Length_High;
    ctx->Message_Block[60] = ctx->Length_Low >> 24;
    ctx->Message_Block[61] = ctx->Length_Low >> 16;
    ctx->Message_Block[62] = ctx->Length_Low >> 8;
    ctx->Message_Block[63] = ctx->Length_Low;
    GSSHA1ProcessMessageBlock(ctx);
}

#pragma thumb reset

