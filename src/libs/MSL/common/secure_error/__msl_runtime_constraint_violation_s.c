#include <nitro/types.h>

#pragma thumb on

typedef void (*Fn_020e36c8)(void *a, void *b, void *c);
extern Fn_020e36c8 sConstraintHandler_secure_error;
void ignore_handler_s(void);

void __msl_runtime_constraint_violation_s(void *a, void *b, void *c) {
    if (sConstraintHandler_secure_error) {
        sConstraintHandler_secure_error(a, b, c);
    } else {
        ignore_handler_s();
    }
}

#pragma thumb reset
