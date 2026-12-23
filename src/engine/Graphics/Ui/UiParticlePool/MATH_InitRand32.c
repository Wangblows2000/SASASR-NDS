#include <nitro/types.h>
typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} UnkRand_020699b0;
#pragma thumb on
void MATH_InitRand32(UnkRand_020699b0 *ctx, u64 seed) {
    ctx->x = seed;
    ctx->mul = 0x5D588B656C078965ULL;
    ctx->add = 0x269EC3ULL;
}
#pragma thumb reset
