#ifndef W40_SWAP_H
#define W40_SWAP_H
#include <nitro/types.h>

#define W40_SWAP16(x) ((u16)(((u8)((x) >> 8)) | (((x) << 8) & 0xff00)))
#define W40_SWAP32(x) ((u32)(((u8)((x) >> 24)) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000)))

#endif
