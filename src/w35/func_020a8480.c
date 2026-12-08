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
    u8 pad2[0xf0 - 0xcc];
} Info_020a8480;

typedef struct {
    u8 pad[0x10];
    Info_020a8480 *info;
} Obj_020a8480;

void func_020a850c(Obj_020a8480 *x);
void *func_0209c67c(u32 size);
char *func_0209c140(const char *s);

BOOL func_020a8480(u8 **p, Obj_020a8480 *x, Info_020a8480 *d) {
    u8 *o = *p;
    Info_020a8480 *n;
    if (*(u32 *)(o + 0x100) == 0)
        return TRUE;
    func_020a850c(x);
    n = func_0209c67c(sizeof(Info_020a8480));
    x->info = n;
    if (n != 0) {
        *n = *d;
        x->info->s0 = func_0209c140(d->s0);
        x->info->s4 = func_0209c140(d->s4);
        x->info->s8 = func_0209c140(d->s8);
        x->info->sc = func_0209c140(d->sc);
        x->info->s10 = func_0209c140(d->s10);
        x->info->s14 = func_0209c140(d->s14);
        x->info->sc8 = func_0209c140(d->sc8);
    }
    if (x->info != 0)
        return TRUE;
    return FALSE;
}

#pragma thumb reset
