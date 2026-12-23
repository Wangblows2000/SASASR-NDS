#include <nitro/types.h>

#pragma thumb on

extern char data_02111514[];
extern char data_02111528[];
extern char data_02111560[];
extern char data_02111578[];

s32 GSISocketSelect(s32 sock, s32 *rd, s32 *wr, s32 *ex);
void gsDebugFormat(int a, int b, int c, const char *fmt, ...);
void gpiSetError(void *p, int code, const char *msg);
void gpiCallErrorCallback(void *p, u32 a, s32 type);

int gpiCheckSocketConnect(void *p, s32 sock, s32 *out) {
    s32 wr = 0;
    s32 ex = 0;
    s32 r = GSISocketSelect(sock, 0, &wr, &ex);
    if (r == -1) {
        gsDebugFormat(1, 0, 1, data_02111514);
        gpiSetError(p, 5, data_02111528);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    if (r > 0) {
        if (ex != 0) {
            gsDebugFormat(1, 0, 1, data_02111560);
            *out = 4;
            return 0;
        }
        if (wr != 0) {
            gsDebugFormat(1, 0, 8, data_02111578);
            *out = 3;
            return 0;
        }
    }
    *out = 0;
    return 0;
}

#pragma thumb reset
