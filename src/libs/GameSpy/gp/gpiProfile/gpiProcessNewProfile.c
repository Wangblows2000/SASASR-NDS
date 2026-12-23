#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
} Pair_020a9bc0;

typedef struct {
    u8 pad0[0xc];
    Pair_020a9bc0 h;
} Node_020a9bc0;

typedef struct {
    s32 f0;
    s32 f4;
} Req_020a9bc0;

extern char data_02111040[];
extern char data_02111048[];
extern char data_02111078[];
extern char data_02111084[];

BOOL gpiCheckForError(u8 **p, const char *msg, s32 a);
int strncmp(const char *a, const char *b, u32 n);
void gpiSetError(u8 **p, s32 code, const char *msg);
void gpiCallErrorCallback(u8 **p, u32 a, s32 type);
BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n);
int atoi(const char *s);
void *gsimalloc(u32 size);
void gpiSetErrorString(void *p, const char *msg);
int gpiAddCallback(u8 **p, Pair_020a9bc0 h, void *ctx, Node_020a9bc0 *it, s32 type);
void gpiRemoveOperation(u8 **p, Node_020a9bc0 *n);

int gpiProcessNewProfile(u8 **p, Node_020a9bc0 *node, const char *msg) {
    char buf[0x10];
    Pair_020a9bc0 h;
    Req_020a9bc0 *r;
    s32 v;
    int ret;
    if (gpiCheckForError(p, msg, 1))
        return 4;
    if (strncmp(msg, data_02111040, 5) != 0) {
        gpiSetError(p, 1, data_02111048);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    if (!gpiValueForKey(msg, data_02111078, buf, 0x10)) {
        gpiSetError(p, 1, data_02111048);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    v = atoi(buf);
    h = node->h;
    if (h.a != 0) {
        r = gsimalloc(8);
        if (r == 0) {
            gpiSetErrorString(p, data_02111084);
            return 1;
        }
        r->f4 = v;
        r->f0 = 0;
        ret = gpiAddCallback(p, h, r, node, 0);
        if (ret != 0)
            return ret;
    }
    gpiRemoveOperation(p, node);
    return 0;
}

#pragma thumb reset
