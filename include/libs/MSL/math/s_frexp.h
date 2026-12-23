#ifndef LIBS_MSL_MATH_S_FREXP_H
#define LIBS_MSL_MATH_S_FREXP_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

double frexp(double x, int *eptr);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_MATH_S_FREXP_H */
