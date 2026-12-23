#ifndef LIBS_MSL_COMMON_SECURE_ERROR_H
#define LIBS_MSL_COMMON_SECURE_ERROR_H

#include <nitro/types.h>
#include "base.h"

typedef void (*Fn_020e36c8)(void *a, void *b, void *c);

#ifdef __cplusplus
extern "C" {
#endif

extern Fn_020e36c8 sConstraintHandler_secure_error;

void __msl_runtime_constraint_violation_s(void *a, void *b, void *c);
void ignore_handler_s(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_SECURE_ERROR_H */
