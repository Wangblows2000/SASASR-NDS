#ifndef LIBS_MSL_COMMON_ANSI_FILES_H
#define LIBS_MSL_COMMON_ANSI_FILES_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 __files[];

s32 __flush_line_buffered_output_files(void);
s32 __flush_all(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_ANSI_FILES_H */
