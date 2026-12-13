#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

typedef struct UnkObj_020553c8 {
    void *vtbl;    /* 0x00 */
    s32 f4;        /* 0x04 */
    char *f8;      /* 0x08 */
} UnkObj_020553c8;

extern u8 data_02109058[];
extern char data_02109048[];
void *func_02053b88(s32 a, s32 b);
void *func_02038334(u32 size, void *heap);
void func_020d680c(char *dst, const char *fmt, ...);
typedef struct { u32 v; } H553;
typedef struct { H553 h; s32 type; } V553;
void func_0206c1e8(H553 h, s32 b);

void func_020553c8(s32 p0, UnkStruct_w15arg *p1) {
    V553 t;
    void *h = func_02053b88(0xc, 0);
    UnkObj_020553c8 *x = func_02038334(0xc, h);
    if (x != NULL) {
        s32 v = p1->val[0];
        x->vtbl = data_02109058;
        x->f4 = v;
        x->f8 = func_02053b88(v, 0);
        func_020d680c(x->f8, data_02109048);
    }
    t.type = 7;
    t.h.v = (u32)h;
    func_0206c1e8(t.h, 7);
    func_0206c61c(p1->f14, (UnkVar_w15 *)&t);
    func_0206c784((UnkVar_w15 *)&t);
}

#pragma thumb reset
