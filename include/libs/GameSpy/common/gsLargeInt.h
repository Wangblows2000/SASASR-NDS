#ifndef LIBS_GAMESPY_COMMON_GSLARGEINT_H
#define LIBS_GAMESPY_COMMON_GSLARGEINT_H

#include <nitro/types.h>
#include "base.h"

typedef struct gsLargeInt gsLargeInt;
typedef struct gsLargeIntTimer gsLargeIntTimer;
typedef struct gsLargeInt_t gsLargeInt_t;

typedef enum gsLargeIntTimerId {
    LINT_TIMER_MULT = 0,
    LINT_TIMER_ADD = 3,
    LINT_TIMER_SUBTRACT = 4,
    LINT_TIMER_DIV = 5,
    LINT_TIMER_SUB_DIVIDE = 6,
    LINT_TIMER_SQUARE_MOD = 7,
    LINT_TIMER_POWER_MOD = 8,
    LINT_TIMER_COUNT = 9
} gsLargeIntTimerId;

struct gsLargeInt_t {
    /* 000 */ u32 mLength;  /* used words */
    /* 004 */ u32 mData[64];  /* lowest word first, 2048 bits */
};

struct gsLargeInt {
    /* 000 */ u32 length;  /* in words */
    /* 004 */ u32 data[64];
};

struct gsLargeIntTimer {
    /* 000 */ u32 startTime;  /* current_time_hires, low word */
    /* 004 */ u32 totalTime;  /* microseconds, = data_02120f40 */
    /* 008 */ u32 count;  /* 0x08 = data_02120f44 */
    /* 00c */ BOOL isRunning;  /* 0x0c = data_02120f48 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sTimers_gsLargeInt[];
extern u8 data_02120f40[];
extern u8 data_02120f44[];
extern u8 data_02120f48[];

void gsiLargeIntTimerEnter(s32 p0);
void gsiLargeIntTimerExit(s32 p0);
s32 gsiLargeIntCompare(const u32 *a, u32 an, const u32 *b, u32 bn);
BOOL gsiLargeIntStripLeadingZeroes(gsLargeInt_t *a);
BOOL gsiLargeIntAdd(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax);
BOOL gsiLargeIntSubtract(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen);
BOOL gsiLargeIntMult(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax);
BOOL gsLargeIntDiv(const gsLargeInt_t *a, const gsLargeInt_t *m, gsLargeInt_t *q, gsLargeInt_t *r);
BOOL gsiLargeIntDiv(const u32 *a, u32 alen, const gsLargeInt_t *m, gsLargeInt_t *q, gsLargeInt_t *r);
BOOL gsiLargeIntSubDivide(u32 *a, u32 alen, const u32 *b, u32 blen, u32 unused, u32 *qOut);
BOOL gsiLargeIntSquareMod(const gsLargeInt_t *a, const u32 *m, void *out);
BOOL gsLargeIntPowerMod(const gsLargeInt_t *base, const gsLargeInt_t *exp, const gsLargeInt_t *mod, gsLargeInt_t *out);
BOOL gsiLargeIntMultM(const gsLargeInt_t *a, const gsLargeInt_t *b, const gsLargeInt_t *m, u32 n0, gsLargeInt_t *out);
BOOL gsiLargeIntInverseMod(gsLargeInt_t *m, u32 *out);
BOOL gsLargeIntReverseBytes(gsLargeInt_t *b);
void gsLargeIntSetFromMemoryStream(u8 *p0, s32 p1, s32 p2);
BOOL gsLargeIntWriteToMemoryStream(const gsLargeInt_t *b, u8 *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_GSLARGEINT_H */
