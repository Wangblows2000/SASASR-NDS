#ifndef LIBS_MSL_EXTRAS_EXTRAS_H
#define LIBS_MSL_EXTRAS_EXTRAS_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

int __stricmp(const u8 *a, const u8 *b);
void strnicmp(void);
void stricmp(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_EXTRAS_EXTRAS_H */
