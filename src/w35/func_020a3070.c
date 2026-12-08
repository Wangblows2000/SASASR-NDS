#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff48[];
extern char data_0210ff58[];
void func_020abe88(void *p, const char *msg);
int func_020a6340(void *p, const char *a, const char *b, const char *c, const char *d,
                  const char *s1, const char *s2, int z0, int a3, int z1, int a4,
                  void *cb, void *ud);

typedef struct { u32 w[8]; } Res_020a3070;
typedef void (*Cb_020a3070)(void *p, Res_020a3070 *r, void *ud);

int func_020a3070(u8 **p, const char *s1, const char *s2, int a3, int a4, Cb_020a3070 cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (s1 == 0 || s1[0] == 0)
        return 2;
    if (s2 == 0 || s2[0] == 0)
        return 2;
    if (cb == 0) {
        func_020abe88(p, data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a3070 r = {0};
        cb(p, &r, ud);
        return 0;
    }
    return func_020a6340(p, data_0210ff58, data_0210ff58, data_0210ff58, data_0210ff58,
                         s1, s2, 0, a3, 0, a4, (void *)cb, ud);
}

#pragma thumb reset
