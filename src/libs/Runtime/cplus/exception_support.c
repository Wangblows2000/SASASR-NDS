#include <nitro/types.h>
#include "libs/Runtime/cplus/exception_support.h"
#include "libs/MSL/arm/abort_exit.h"

#pragma thumb on

void dthandler(void) {
    abort();
}

s32 _ZSt9terminatev();

void duhandler(void) {
    _ZSt9terminatev();
}

#pragma thumb reset

