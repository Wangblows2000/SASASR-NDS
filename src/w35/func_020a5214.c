#include <nitro/types.h>

#pragma thumb on

extern char data_021102d8[];
int func_020a8700(void *p, char **out);
int func_020a5120(void *p, int a1, int a2, const char *a3, int a4, int a5);
int func_020e3870(const char *a, const char *b);
void func_0209c69c(void *buf);

typedef struct {
    u8 pad[0x10];
    int v;
} Arg_020a5214;

int func_020a5214(void *p, Arg_020a5214 *a1) {
    char *s;
    int r;
    r = func_020a8700(p, &s);
    if (r != 0)
        return r;
    if (s == 0)
        s = data_021102d8;
    r = func_020a5120(p, a1->v, 0x69, s, 0xb00, 0);
    if (r != 0)
        return r;
    {
        char *t = s;
        if (func_020e3870(t, data_021102d8) != 0)
            func_0209c69c(t);
    }
    return 0;
}

#pragma thumb reset
