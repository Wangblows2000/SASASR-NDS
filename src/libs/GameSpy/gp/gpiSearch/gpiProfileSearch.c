#include <nitro/types.h>

#pragma thumb on

extern char data_021111a0[];

void gpiSetErrorString(void *p, const char *msg);
int gpiInitSearchData(u8 **p, u8 **out, s32 a);
void strzcpy(char *dst, const char *src, u32 n);
void _strlwr(char *s);
int gpiStartSearch(u8 **p, u8 *req, s32 a, s32 b, s32 c);

int gpiProfileSearch(u8 **p, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5,
                  s32 v6, s32 v7, s32 v8, s32 v9, s32 v10) {
    u8 *req;
    int r;
    if ((s1 == 0 || s1[0] == 0) && (s3 == 0 || s3[0] == 0) && (s4 == 0 || s4[0] == 0) &&
        (s5 == 0 || s5[0] == 0) && v6 == 0 && (s2 == 0 || s2[0] == 0)) {
        gpiSetErrorString(p, data_021111a0);
        return 2;
    }
    r = gpiInitSearchData(p, &req, 1);
    if (r != 0)
        return r;
    if (s1 == 0)
        req[0x28] = 0;
    else
        strzcpy((char *)(req + 0x28), s1, 0x1f);
    if (s2 == 0)
        req[0x47] = 0;
    else
        strzcpy((char *)(req + 0x47), s2, 0x15);
    if (s3 == 0)
        req[0x5c] = 0;
    else
        strzcpy((char *)(req + 0x5c), s3, 0x33);
    _strlwr((char *)(req + 0x5c));
    if (s4 == 0)
        req[0x8f] = 0;
    else
        strzcpy((char *)(req + 0x8f), s4, 0x1f);
    if (s5 == 0)
        req[0xae] = 0;
    else
        strzcpy((char *)(req + 0xae), s5, 0x1f);
    *(s32 *)(req + 0x134) = v6;
    if (v7 < 0)
        v7 = 0;
    *(s32 *)(req + 0x138) = v7;
    r = gpiStartSearch(p, req, v8, v9, v10);
    if (r != 0)
        return r;
    return 0;
}

#pragma thumb reset
