#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 a;
    s32 b;
} Pair_020a3920;

typedef struct {
    u8 b0;
    u8 pad1[0x100 - 1];
    s32 f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    u8 pad110[0x1a4 - 0x110];
    s32 f1a4;
    Pair_020a3920 tab[9];
    u8 pad1f0[0x5b8 - 0x1f0];
    s32 f5b8;
    u8 pad5bc[4];
    s32 f5c0;
    u8 pad5c4[0x608 - 0x5c4];
    s32 f608;
    s32 f60c;
    u8 pad610[0x634 - 0x610];
} Obj_020a3920;

void *gsimalloc(u32 size);
void gsifree(void *p);
void memset(void *dst, s32 c, u32 n);
BOOL gpiInitProfiles(Obj_020a3920 **p);
int gpiReset(Obj_020a3920 **p);
void gpiDestroy(Obj_020a3920 **p);
void SocketStartUp(void);
u32 current_time(void);
void srand(u32 seed);

int gpiInitialize(Obj_020a3920 **out, s32 a1, s32 a2, s32 a3) {
    Obj_020a3920 *o;
    int rc;
    int i;
    *out = 0;
    o = gsimalloc(sizeof(Obj_020a3920));
    if (o == 0)
        return 1;
    memset(o, 0, sizeof(Obj_020a3920));
    o->b0 = 0;
    o->f5b8 = 0;
    o->f100 = 1;
    o->f104 = 0;
    o->f108 = 0;
    o->f10c = 0;
    o->f608 = a1;
    o->f60c = a2;
    o->f1a4 = a3;
    if (gpiInitProfiles(&o) == 0) {
        gsifree(o);
        return 1;
    }
    o->f5c0 = 0;
    for (i = 0; i < 9; i++) {
        o->tab[i].a = 0;
        o->tab[i].b = 0;
    }
    rc = gpiReset(&o);
    if (rc != 0) {
        gpiDestroy(&o);
        return rc;
    }
    SocketStartUp();
    srand(current_time());
    *out = o;
    return 0;
}

#pragma thumb reset
