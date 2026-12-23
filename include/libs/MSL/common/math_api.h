#ifndef LIBS_MSL_COMMON_MATH_API_H
#define LIBS_MSL_COMMON_MATH_API_H

#include <nitro/types.h>
#include "base.h"

#define MATH_CRC16_POLY_REV 0xa001
#define MATH_CRC32_POLY_REV 0xedb88320

#ifdef __cplusplus
extern "C" {
#endif

u8 __msl_generic_count_bits64(u64 x);
int __signbitd(double x);
int __fpclassifyd(double x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_MATH_API_H */
