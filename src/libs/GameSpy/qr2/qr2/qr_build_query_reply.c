#include <nitro/types.h>

#pragma thumb on

void qr_build_partial_query_reply(void *a, void *b, s32 idx, s32 c, s32 d);

void qr_build_query_reply(void *a, void *b, s32 c0, s32 d0, s32 c1, s32 d1, s32 c2, s32 d2) {
    qr_build_partial_query_reply(a, b, 0, c0, d0);
    qr_build_partial_query_reply(a, b, 1, c1, d1);
    qr_build_partial_query_reply(a, b, 2, c2, d2);
}

#pragma thumb reset
