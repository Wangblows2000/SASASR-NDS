#include <nitro/types.h>
#include "libs/MSL/common/secure_error.h"

#pragma thumb on

void __msl_runtime_constraint_violation_s(void *a, void *b, void *c) {
    if (sConstraintHandler_secure_error) {
        sConstraintHandler_secure_error(a, b, c);
    } else {
        ignore_handler_s();
    }
}

void ignore_handler_s(void) {
}

#pragma thumb reset

