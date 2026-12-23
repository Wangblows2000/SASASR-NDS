#ifndef LIBS_NITROSDK_MATH_CHECKSUM_H
#define LIBS_NITROSDK_MATH_CHECKSUM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

u8 MATH_CalcChecksum8(const u8 *p, u32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MATH_CHECKSUM_H */
