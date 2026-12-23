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

void gpiFreeInfoCache(Obj_020a8480 *x);
void *gsimalloc(u32 size);
char *goastrdup(const char *s);

BOOL gpiSetInfoCache(u8 **p, Obj_020a8480 *x, Info_020a8480 *d) {
    u8 *o = *p;
    Info_020a8480 *n;
    if (*(u32 *)(o + 0x100) == 0)
        return TRUE;
    gpiFreeInfoCache(x);
    n = gsimalloc(sizeof(Info_020a8480));
    x->info = n;
    if (n != 0) {
        *n = *d;
        x->info->s0 = goastrdup(d->s0);
        x->info->s4 = goastrdup(d->s4);
        x->info->s8 = goastrdup(d->s8);
        x->info->sc = goastrdup(d->sc);
        x->info->s10 = goastrdup(d->s10);
        x->info->s14 = goastrdup(d->s14);
        x->info->sc8 = goastrdup(d->sc8);
    }
    if (x->info != 0)
        return TRUE;
    return FALSE;
}

#pragma thumb reset
