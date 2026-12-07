#include <nitro/types.h>
#include "w9/kroot.h"

#pragma thumb on

extern void func_0203ae94(W9KRoot *ids, u32 base, W9KSet *s);

void func_0203af64(W9KRoot *self) {
    u32 i;
    if (self->base != 0) {
        self->count = self->base->count;
        self->tab = self->base->tab;
        for (i = 0; i < self->count; i++) {
            self->tab[i] = (u32)((u8 *)self->base + self->tab[i]);
            func_0203ae94(self, (u32)self->base, (W9KSet *)self->tab[i]);
        }
    }
}

#pragma thumb reset
