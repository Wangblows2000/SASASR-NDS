#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

void func_0206f11c(void) {
    s32 one = 1;
    W23Ctx *p = (W23Ctx *)func_0206f1cc(1);
    if (p != NULL) {
        if (p->flags & 0x10) {
            void *q = func_0206f1cc(0x10);
            p->flags &= 0xef;
            p->free(one, q, 0xd28);
        }
        if (p->flags & 8) {
            void *q = func_0206f1cc(8);
            p->flags &= 0xf7;
            p->free(1, q, 0xc);
        }
        if (p->flags & 4) {
            void *q = func_0206f1cc(4);
            p->flags &= 0xfb;
            p->free(1, q, 0x58);
        }
        if (p->flags & 2) {
            void *q = func_0206f1cc(2);
            p->flags &= 0xfd;
            p->free(1, q, 0x2300);
        }
        if (p->flags & 1) {
            p->flags &= 0xfe;
            p->free(1, p, 0xcc);
            data_0211bf5c.cur = NULL;
        }
    }
}

#pragma thumb reset
