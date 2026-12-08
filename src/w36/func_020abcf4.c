#include <nitro/types.h>

#pragma thumb on

extern char data_02111514[];
extern char data_02111528[];
extern char data_02111560[];
extern char data_02111578[];

s32 func_0209be58(s32 sock, s32 *rd, s32 *wr, s32 *ex);
void func_0209c578(int a, int b, int c, const char *fmt, ...);
void func_020abe6c(void *p, int code, const char *msg);
void func_020a5dac(void *p, u32 a, s32 type);

int func_020abcf4(void *p, s32 sock, s32 *out) {
    s32 wr = 0;
    s32 ex = 0;
    s32 r = func_0209be58(sock, 0, &wr, &ex);
    if (r == -1) {
        func_0209c578(1, 0, 1, data_02111514);
        func_020abe6c(p, 5, data_02111528);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    if (r > 0) {
        if (ex != 0) {
            func_0209c578(1, 0, 1, data_02111560);
            *out = 4;
            return 0;
        }
        if (wr != 0) {
            func_0209c578(1, 0, 8, data_02111578);
            *out = 3;
            return 0;
        }
    }
    *out = 0;
    return 0;
}

#pragma thumb reset
