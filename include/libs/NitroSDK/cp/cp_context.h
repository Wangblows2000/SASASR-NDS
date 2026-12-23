#ifndef LIBS_NITROSDK_CP_CP_CONTEXT_H
#define LIBS_NITROSDK_CP_CP_CONTEXT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void CP_SaveContext(void);
void CPi_RestoreContext(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CP_CP_CONTEXT_H */
