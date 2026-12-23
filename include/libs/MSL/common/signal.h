#ifndef LIBS_MSL_COMMON_SIGNAL_H
#define LIBS_MSL_COMMON_SIGNAL_H

#include <nitro/types.h>
#include "base.h"

typedef void (*SigFn_020e36e4)(int sig);

#ifdef __cplusplus
extern "C" {
#endif

extern SigFn_020e36e4 signal_funcs[];

int raise(int sig);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_SIGNAL_H */
