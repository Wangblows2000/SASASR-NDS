#ifndef LIBS_MSL_COMMON_ANSI_FP_H
#define LIBS_MSL_COMMON_ANSI_FP_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkDec_020e4a30 UnkDec_020e4a30;
typedef struct decform decform;
typedef struct decimal decimal;

#define SIGDIGLEN 32

struct decform {
    /* 000 */ char style;  /* 0 in both callers, not read */
    /* 001 */ char unk_1;
    /* 002 */ short digits;  /* 32 in both callers */
};

struct decimal {
    /* 000 */ char sign;  /* 1 = negative */
    /* 001 */ char unk_1;
    /* 002 */ short exp;
    /* 004 */ struct { u8 length; u8 text[SIGDIGLEN]; u8 unk_21; } sig;
};

struct UnkDec_020e4a30 {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern float __float_huge;
extern double digit_values[];
extern const char data_021140a4[];
extern const char data_021140d4[];
extern const char data_021140fc[];
extern const char data_02114114[];
extern const char data_02114124[];
extern const char data_0211412c[];
extern const char data_02114134[];
extern const char data_0211413c[];
extern const char data_02114144[];
extern const char data_02114148[];
extern const char data_0211414c[];
extern const char data_02114150[];
extern const char data_02114154[];
extern const char data_02114158[];
extern const char data_0211415c[];
extern const char data_02114160[];
extern const char data_02114164[];
extern const char data_02114168[];
extern const char data_0211416c[];
extern const char data_02114170[];
extern const char data_02114174[];
extern u8 data_02114178[];

int __must_round(UnkDec_020e4a30 *d, int pos);
void __dorounddecup(decimal *d, int pos);
void __rounddec(u8 *p0, s32 p1);
void __ull2dec(decimal *d, u64 v);
void __timesdec(decimal *res, const decimal *a, const decimal *b);
void __str2dec(decimal *d, const u8 *s, s16 exp);
void __two_exp(decimal *d, int n);
BOOL __equals_dec(decimal *a, decimal *b);
BOOL __less_dec(const decimal *a, const decimal *b);
void __minus_dec(decimal *r, const decimal *a, const decimal *b);
void __num2dec_internal(decimal *d, double x);
void __num2dec(const decform *f, double x, decimal *d);
double __dec2num(const decimal *src);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_ANSI_FP_H */
