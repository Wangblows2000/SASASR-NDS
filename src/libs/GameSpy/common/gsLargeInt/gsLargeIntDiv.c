#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209cd8c;

BOOL gsiLargeIntDiv(const u32 *a, u32 alen, const UnkBn_0209cd8c *m, UnkBn_0209cd8c *q, UnkBn_0209cd8c *r);

BOOL gsLargeIntDiv(const UnkBn_0209cd8c *a, const UnkBn_0209cd8c *m, UnkBn_0209cd8c *q, UnkBn_0209cd8c *r) {
    return gsiLargeIntDiv(a->d, a->len, m, q, r);
}

#pragma thumb reset
