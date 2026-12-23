#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

void DWCi_AC_FreeAllMemory(void) {
    s32 one = 1;
    W23Ctx *p = (W23Ctx *)DWCi_AC_GetMemory(1);
    if (p != NULL) {
        if (p->flags & 0x10) {
            void *q = DWCi_AC_GetMemory(0x10);
            p->flags &= 0xef;
            p->free(one, q, 0xd28);
        }
        if (p->flags & 8) {
            void *q = DWCi_AC_GetMemory(8);
            p->flags &= 0xf7;
            p->free(1, q, 0xc);
        }
        if (p->flags & 4) {
            void *q = DWCi_AC_GetMemory(4);
            p->flags &= 0xfb;
            p->free(1, q, 0x58);
        }
        if (p->flags & 2) {
            void *q = DWCi_AC_GetMemory(2);
            p->flags &= 0xfd;
            p->free(1, q, 0x2300);
        }
        if (p->flags & 1) {
            p->flags &= 0xfe;
            p->free(1, p, 0xcc);
            sMemory_ac_main.cur = NULL;
        }
    }
}

#pragma thumb reset
