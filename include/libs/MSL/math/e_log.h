#ifndef LIBS_MSL_MATH_E_LOG_H
#define LIBS_MSL_MATH_E_LOG_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern double zero_e_log;

double __ieee754_log(double x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_MATH_E_LOG_H */
