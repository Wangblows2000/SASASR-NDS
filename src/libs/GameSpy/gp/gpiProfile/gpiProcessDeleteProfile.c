#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 a; u32 b; } Pair_020a9d34;

typedef struct {
    u8 pad0[0xc];
    Pair_020a9d34 h;
} Req_020a9d34;

typedef struct {
    u32 a;
    u32 b;
} Ctx_020a9d34;

extern char data_02111094[];
extern char data_02111048[];
extern char data_02111084[];

BOOL gpiCheckForError(u8 **p, const char *s, s32 n);
s32 strncmp(const void *a, const void *b, u32 n);
void gpiSetError(void *p, int code, const char *msg);
void gpiSetErrorString(void *p, const char *msg);
void gpiCallErrorCallback(void *p, u32 a, s32 type);
int gpiAddCallback(void *p, Pair_020a9d34 h, void *ctx, void *it, s32 type);
void gpiRemoveOperation(u8 **p, Req_020a9d34 *r);
void *gsimalloc(u32 size);

int gpiProcessDeleteProfile(u8 **p, Req_020a9d34 *r, const char *s) {
    u8 *o = *p;
    Pair_020a9d34 h;
    Ctx_020a9d34 *x;
    int ret;
    if (gpiCheckForError(p, s, 1)) {
        return 4;
    }
    if (strncmp(s, data_02111094, 5) != 0) {
        gpiSetError(p, 1, data_02111048);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    h = r->h;
    if (h.a != 0) {
        x = gsimalloc(8);
        if (x == 0) {
            gpiSetErrorString(p, data_02111084);
            return 1;
        }
        x->b = *(u32 *)(o + 0x1a0);
        x->a = 0;
        ret = gpiAddCallback(p, h, x, r, 0);
        if (ret != 0) {
            return ret;
        }
    }
    gpiRemoveOperation(p, r);
    return 0;
}

#pragma thumb reset
