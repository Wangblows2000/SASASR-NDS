#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 a; u32 b; } Pair_020abacc;

typedef struct {
    u8 pad0[0xc];
    Pair_020abacc h;
} Req_020abacc;

extern char data_021114a0[];
extern char data_021114a8[];
extern char data_021114d8[];

BOOL gpiCheckForError(u8 **p, const char *s, s32 n);
s32 strncmp(const void *a, const void *b, u32 n);
void gpiSetError(void *p, int code, const char *msg);
void gpiSetErrorString(void *p, const char *msg);
void gpiCallErrorCallback(void *p, u32 a, s32 type);
int gpiAddCallback(void *p, Pair_020abacc h, void *ctx, void *it, s32 type);
void gpiRemoveOperation(u8 **p, Req_020abacc *r);
void *gsimalloc(u32 size);

int gpiProcessRegisterUniqueNick(u8 **p, Req_020abacc *r, const char *s) {
    Pair_020abacc h;
    u32 *x;
    int ret;
    if (gpiCheckForError(p, s, 1)) {
        return 4;
    }
    if (strncmp(s, data_021114a0, 4) != 0) {
        gpiSetError(p, 1, data_021114a8);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    h = r->h;
    if (h.a != 0) {
        x = gsimalloc(4);
        if (x == 0) {
            gpiSetErrorString(p, data_021114d8);
            return 1;
        }
        *x = 0;
        ret = gpiAddCallback(p, h, x, r, 0);
        if (ret != 0) {
            return ret;
        }
    }
    gpiRemoveOperation(p, r);
    return 0;
}

#pragma thumb reset
