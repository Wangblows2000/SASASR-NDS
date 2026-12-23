#include <nitro/types.h>
#include "w9/kroot.h"

#pragma thumb on

extern const char data_02107c3c[];
extern const char data_02107c40[];
extern const char data_02107c48[];
extern const char data_02107c4c[];

void ParamFile_ctor(W9KRoot *self) {
    self->kC = W9_HashName(data_02107c3c);
    self->k10 = W9_HashName(data_02107c40);
    self->k14 = W9_HashName(data_02107c48);
    self->k18 = W9_HashName(data_02107c4c);
}

#pragma thumb reset
