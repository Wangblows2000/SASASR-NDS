#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

u16 func_020c4544(const W43CMap *m, u16 c);

u16 func_020c45d4(const W43Font *f, u16 c) {
    const W43CMap *m = f->res->cmap;
    while (m != 0) {
        if (m->start <= c && c <= m->end) {
            return func_020c4544(m, c);
        }
        m = m->next;
    }
    return 0xffff;
}

#pragma thumb reset
