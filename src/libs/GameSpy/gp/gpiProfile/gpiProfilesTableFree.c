#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    void *a;
    void *b;
} UnkSub8_020a9ae8;

typedef struct {
    u8 pad0[0x8];
    void *a;
    void *b;
    void *c;
    void *d;
    u8 pad18[0x38 - 0x18];
    void *e;
} UnkSubC_020a9ae8;

typedef struct {
    u8 pad0[0x8];
    UnkSub8_020a9ae8 *s8;
    UnkSubC_020a9ae8 *sc;
    u8 pad10[0x4];
    void *p14;
    u8 pad18[0x4];
    void *p1c;
} UnkStruct_020a9ae8;

void gsifree(void *p);
void ArrayFree(void *p);
void gpiFreeInfoCache(UnkStruct_020a9ae8 *p);

void gpiProfilesTableFree(UnkStruct_020a9ae8 *o) {
    if (o->s8 != 0) {
        gsifree(o->s8->a);
        o->s8->a = 0;
        gsifree(o->s8->b);
        o->s8->b = 0;
        gsifree(o->s8);
        o->s8 = 0;
    }
    if (o->sc != 0) {
        gsifree(o->sc->a);
        o->sc->a = 0;
        gsifree(o->sc->b);
        o->sc->b = 0;
        gsifree(o->sc->c);
        o->sc->c = 0;
        gsifree(o->sc->d);
        o->sc->d = 0;
        if (o->sc->e != 0) {
            ArrayFree(o->sc->e);
            o->sc->e = 0;
        }
        gsifree(o->sc);
        o->sc = 0;
    }
    gpiFreeInfoCache(o);
    gsifree(o->p14);
    o->p14 = 0;
    gsifree(o->p1c);
    o->p1c = 0;
}

#pragma thumb reset
