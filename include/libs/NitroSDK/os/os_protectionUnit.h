#ifndef LIBS_NITROSDK_OS_OS_PROTECTIONUNIT_H
#define LIBS_NITROSDK_OS_OS_PROTECTIONUNIT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void OS_EnableProtectionUnit(void);
void OS_DisableProtectionUnit(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_PROTECTIONUNIT_H */
