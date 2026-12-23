#ifndef LIBS_MSL_MATH_E_POW_H
#define LIBS_MSL_MATH_E_POW_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern const double dp_h[2];
extern const double bp[2];
extern const double dp_l[2];

double __ieee754_pow(double x, double y);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_MATH_E_POW_H */
