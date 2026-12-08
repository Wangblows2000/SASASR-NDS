#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *s0;
    char *s4;
    char *s8;
    char *sc;
    char *s10;
    char *s14;
    u8 pad[0xc8 - 0x18];
    char *sc8;
} Info_020a850c;

typedef struct {
    u8 pad[0x10];
    Info_020a850c *info;
} Obj_020a850c;

void func_0209c69c(void *buf);

void func_020a850c(Obj_020a850c *x) {
    if (x->info != 0) {
        func_0209c69c(x->info->s0);
        x->info->s0 = 0;
        func_0209c69c(x->info->s4);
        x->info->s4 = 0;
        func_0209c69c(x->info->s8);
        x->info->s8 = 0;
        func_0209c69c(x->info->sc);
        x->info->sc = 0;
        func_0209c69c(x->info->s10);
        x->info->s10 = 0;
        func_0209c69c(x->info->s14);
        x->info->s14 = 0;
        func_0209c69c(x->info->sc8);
        x->info->sc8 = 0;
        func_0209c69c(x->info);
        x->info = 0;
    }
}

#pragma thumb reset
