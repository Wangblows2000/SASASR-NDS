#ifndef LIBS_MSL_COMMON_PRINTF_H
#define LIBS_MSL_COMMON_PRINTF_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_mutex.h"

typedef struct OSMutex OSMutex;
typedef struct Spec_020e1abc Spec_020e1abc;
typedef struct Spec_020e1e90 Spec_020e1e90;
typedef struct __OutStrCtrl __OutStrCtrl;
typedef struct decimal decimal;
typedef struct print_format print_format;
typedef struct printfStr printfStr;

struct __OutStrCtrl {
    /* 000 */ char *CharStr;
    /* 004 */ size_t MaxCharCount;
    /* 008 */ size_t CharsWritten;
};

struct print_format {
    /* 000 */ u8 justification_options;
    /* 001 */ u8 sign_options;
    /* 002 */ u8 precision_specified;  /* Spec_* call it pad_zero, which is wrong */
    /* 003 */ u8 alternate_form;
    /* 004 */ u8 argument_options;
    /* 005 */ u8 conversion_char;  /* FFh = bad conversion, printed as text */
    /* 006 */ u8 pad_6[0x2];
    /* 008 */ int field_width;  /* more than 509 = bad conversion */
    /* 00c */ int precision;
};

struct printfStr {
    /* 000 */ u32 len;  /* characters that still fit */
    /* 004 */ char *cur;  /* write position, advances even when nothing fits */
    /* 008 */ char *base;  /* start, only read by STD_TVSNPrintf for the final terminator and the result */
};

typedef void *(*UnkWrite_020e2334)(void *arg, const u8 *s, u32 n);

struct Spec_020e1abc {
    u8 justify;     /* 0x00 */
    u8 sign_mode;   /* 0x01 */
    u8 pad_zero;    /* 0x02 */
    u8 alt;         /* 0x03 */
    u8 f4;          /* 0x04 */
    u8 conv;        /* 0x05 */
    u8 _6[2];
    s32 width;      /* 0x08 */
    s32 prec;       /* 0x0c */
};

struct Spec_020e1e90 {
    u8 justify;     /* 0x00 */
    u8 sign_mode;   /* 0x01 */
    u8 pad_zero;    /* 0x02 */
    u8 alt;         /* 0x03 */
    u8 f4;          /* 0x04 */
    u8 conv;        /* 0x05 */
    u8 _6[2];
    s32 width;      /* 0x08 */
    s32 prec;       /* 0x0c */
};

#ifdef __cplusplus
extern "C" {
#endif

extern const char data_02114028[5];
extern const char data_02114030[5];
extern const char data_02114038[4];
extern const char data_0211403c[4];
extern const char data_02114040[5];
extern const char data_02114048[5];
extern const char data_02114050[4];
extern const char data_02114054[4];
extern const u16 data_02114058[];
extern const u8 data_0211405c[];
extern OSMutex data_0212ca94;

const u8 *parse_format_printf(const u8 *fmt, char **ap, print_format *out);
char *long2str(s32 num, char *end, print_format spec);
char *longlong2str(s64 num, char *end, print_format spec);
char *double2hex(double x, char *end, Spec_020e1abc spec);
void round_decimal(decimal *d, int n);
char *float2str(double x, char *end, Spec_020e1e90 spec);
s32 __pformatter(UnkWrite_020e2334 write, void *arg, const u8 *fmt, u8 *ap, s32 secure);
s32 __FileWrite(s32 p0, s32 p1, s32 p2);
s32 __StringWrite(u8 *p0, s32 p1, s32 p2);
s32 printf(const char *fmt, ...);
u32 vsnprintf(char *s, u32 n, const char *fmt, char *ap);
void vsprintf(s32 p0, s32 p1, s32 p2);
u32 sprintf(char *s, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_PRINTF_H */
