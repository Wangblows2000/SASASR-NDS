#ifndef LIBS_NITROSDK_MATH_CRC_H
#define LIBS_NITROSDK_MATH_CRC_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void MATHi_CRC8InitTable(u8 *table, u32 poly);
void MATHi_CRC8Update(const u8 *table, u8 *crcp, const u8 *data, u32 len);
void MATHi_CRC16InitTableRev(u16 *table, u32 poly);
void MATHi_CRC16UpdateRev(const u16 *table, u16 *crcp, const u8 *data, u32 len);
void MATHi_CRC32InitTableRev(u32 *table, u32 poly);
void MATHi_CRC32UpdateRev(const u32 *table, u32 *crcp, const u8 *data, u32 len);
u8 MATH_CalcCRC8(void *a, void *b, void *c);
u16 MATH_CalcCRC16(void *a, void *b, void *c);
u32 MATH_CalcCRC32(void *a, void *b, void *c);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MATH_CRC_H */
