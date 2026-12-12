#include <nitro/types.h>

extern char data_021092ac[];
extern char data_021092b4[];
extern char data_021092b8[];
extern char data_021092c0[];
extern const char *data_02109268[];
s32 func_02057184(const char *a, const char *b, u32 n);
char *func_02056768(const char *s, u32 n, const char *key, u32 keylen);
char *func_02057074(const char *s, s32 c, u32 n);
void func_02056f80(s32 *out, const char *s);

#pragma thumb on
char *func_020568b8(void *unused, char *s, u32 len, s32 *out1, u32 *out2)
{
    char *end;
    u32 n;
    char *p;
    char *q;

    if (func_02057184(s, data_021092ac, 5) != 0) {
        return NULL;
    }
    end = func_02056768(s, len, data_021092b4, 2);
    if (end == NULL) {
        return NULL;
    }
    n = end - s;
    p = func_02056768(s, n, data_021092b8, 7);
    if (p != NULL) {
        q = func_02057074(p, '"', end - p);
        if (q != NULL) {
            char *q1 = q + 1;
            if (func_02057074(q1, '"', end - q1) != NULL) {
                s32 v;
                func_02056f80(&v, q1);
                *out1 = v;
            }
        }
    }
    p = func_02056768(s, n, data_021092c0, 8);
    if (p != NULL) {
        q = func_02057074(p, '"', end - p);
        if (q != NULL) {
            char *q1 = q + 1;
            char *r = func_02057074(q1, '"', end - q1);
            if (r != NULL) {
                u32 i;
                u32 l;
                i = 0;
                l = r - q1;
                for (; i < 2; i++) {
                    if (func_02057184(q1, data_02109268[i], l) == 0) {
                        *out2 = i;
                        break;
                    }
                }
            }
        }
    }
    return end + 2;
}
#pragma thumb reset
