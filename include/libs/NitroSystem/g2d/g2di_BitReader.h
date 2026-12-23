#ifndef LIBS_NITROSYSTEM_G2D_G2DI_BITREADER_H
#define LIBS_NITROSYSTEM_G2D_G2DI_BITREADER_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSiG2dBitReader NNSiG2dBitReader;

struct NNSiG2dBitReader {
    /* 000 */ const u8 *pSrc;
    /* 004 */ s8 numRestBits;  /* unread bits in current */
    /* 005 */ u8 current;
};

#ifdef __cplusplus
extern "C" {
#endif

u32 NNSi_G2dBitReaderRead(NNSiG2dBitReader *r, int n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2DI_BITREADER_H */
