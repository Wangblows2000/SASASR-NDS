#ifndef LIBS_MSL_COMMON_WCHAR_IO_H
#define LIBS_MSL_COMMON_WCHAR_IO_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkFile_020e49b8 UnkFile_020e49b8;

struct UnkFile_020e49b8 {
    u32 _0;
    u32 _4_0 : 7;
    u32 kind : 3;
    u32 orient : 2;
    u32 _4_c : 20;
};

#ifdef __cplusplus
extern "C" {
#endif

int fwide(UnkFile_020e49b8 *f, int mode);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_WCHAR_IO_H */
