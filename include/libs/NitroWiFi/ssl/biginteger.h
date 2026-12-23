#ifndef LIBS_NITROWIFI_SSL_BIGINTEGER_H
#define LIBS_NITROWIFI_SSL_BIGINTEGER_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 count_digits(const u16 *a, s32 n);
s32 CPSi_big_sign(s32 p0, s32 p1);
void CPSi_big_add(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_add_small(u16 *r, const u16 *a, u32 c, s32 n);
void CPSi_big_negate(u16 *a, s32 n);
void CPSi_big_sub(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_subsmall(u16 *r, const u16 *a, u32 c, s32 n);
s32 CPSi_big_compare(const u16 *a, const u16 *b, s32 n);
void CPSi_big_add_part(u16 *a, u32 carry, s32 i, s32 n);
void CPSi_big_mult(u16 *r, const u16 *a, const u16 *b, s32 n);
void CPSi_big_mult_small(u16 *r, const u16 *a, u32 m, s32 n);
void CPSi_big_sqr(u16 *r, const u16 *a, s32 n);
void CPSi_big_div(u16 *q, u16 *a, u16 *b, u16 *r, s32 n, u16 *tmp);
void CPSi_big_power(u16 *r, u16 *a, u16 *e, s32 n, u16 *m);
void CPSi_big_modinv(u16 *out, u16 *a, u16 *m, s32 n, u16 *tmp);
void CPSi_big_montmult(u16 *x, u16 *tmp, const u16 *b, s32 n, s32 k, const u16 *m, const u16 *mi, u16 *t1, u16 *t2);
void CPSi_big_montpower(u16 *out, u16 *a, u16 *e, s32 n, u16 *m);
void CPSi_big_from_char(u16 *r, const u8 *in, s32 len, s32 n);
void CPSi_char_from_big(u8 *out, const u16 *a, s32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SSL_BIGINTEGER_H */
