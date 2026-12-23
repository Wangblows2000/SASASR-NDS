#include <nitro/types.h>
typedef volatile u64 vu64;

#define REG_DIVCNT   (*(vu16 *)0x04000280)
#define REG_DIV_NUMER (*(vu64 *)0x04000290)
#define REG_DIV_NUMER_L (*(vu32 *)0x04000290)
#define REG_DIV_DENOM (*(vu64 *)0x04000298)
#define REG_DIV_RESULT (*(u64 *)0x040002a0)
#define REG_DIV_RESULT_L (*(u32 *)0x040002a0)
#define REG_DIVREM_RESULT_L (*(vu32 *)0x040002a8)

static inline void div32(u32 n, u32 d) {
    REG_DIVCNT = 0;
    REG_DIV_NUMER_L = n;
    REG_DIV_DENOM = d;
}
static inline void div64(u64 n, u32 d) {
    REG_DIVCNT = 1;
    REG_DIV_NUMER = n;
    REG_DIV_DENOM = d;
}
static inline void waitDiv(void) {
    while (REG_DIVCNT & 0x8000) {}
}
static inline s32 getRes32(void) {
    s32 r;
    waitDiv();
    r = (s32)REG_DIV_RESULT_L;
    waitDiv();
    return r;
}
static inline s64 getRes64(void) {
    s64 r;
    waitDiv();
    r = (s64)REG_DIV_RESULT;
    waitDiv();
    return r;
}
static inline s32 getRem32(void) {
    return (s32)REG_DIVREM_RESULT_L;
}

#pragma thumb on
void FriendRoster_FormatFriendKey(u64 value, char *buf) {
    int pos = 0xf;
    int i;
    s32 q32;
    s64 q64;
    buf[--pos] = 0;
    for (i = 0; i < 12; i++) {
        if (value < 0x80000000ULL) {
            div32((u32)value, 10);
            q32 = getRes32();
            value = q32;
        } else {
            div64(value, 10);
            q64 = getRes64();
            value = q64;
        }
        buf[--pos] = getRem32() + '0';
        if (pos == 5 || pos == 10) {
            buf[--pos] = '-';
        }
    }
}
#pragma thumb reset
