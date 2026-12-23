#include <nitro/types.h>
#include "w34/sha1.h"

#pragma thumb on

typedef struct {
    u32 k[4];
} UnkSha1K_0209dae4;

extern const UnkSha1K_0209dae4 sRoundConstants_gsSHA1;

#define ROL(n, x) (((x) << (n)) | ((x) >> (32 - (n))))

void GSSHA1ProcessMessageBlock(W34Sha1 *ctx) {
    UnkSha1K_0209dae4 K = sRoundConstants_gsSHA1;
    u32 W[80];
    s32 t;
    u32 temp;
    u32 A, B, C, D, E;

    for (t = 0; t < 16; t++) {
        W[(u32)t] = ctx->block[t * 4] << 24;
        W[(u32)t] |= ctx->block[t * 4 + 1] << 16;
        W[(u32)t] |= ctx->block[t * 4 + 2] << 8;
        W[(u32)t] |= ctx->block[t * 4 + 3];
    }
    for (t = 16; t < 80; t++) {
        W[t] = ROL(1, W[t - 3] ^ W[t - 8] ^ W[t - 14] ^ W[t - 16]);
    }
    A = ctx->h[0];
    B = ctx->h[1];
    C = ctx->h[2];
    D = ctx->h[3];
    E = ctx->h[4];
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
    ctx->h[0] += A;
    ctx->h[1] += B;
    ctx->h[2] += C;
    ctx->h[3] += D;
    ctx->h[4] += E;
    ctx->idx = 0;
}

#pragma thumb reset
