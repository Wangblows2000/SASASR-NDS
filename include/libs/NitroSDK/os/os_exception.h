#ifndef LIBS_NITROSDK_OS_OS_EXCEPTION_H
#define LIBS_NITROSDK_OS_OS_EXCEPTION_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 OSi_DebuggerHandler[];
extern u8 OSi_UserExceptionHandlerArg[];
extern u8 OSi_UserExceptionHandler[];
extern u8 OSi_ExContext[];

void OS_InitException(void);
void OSi_ExceptionHandler(void);
void OSi_GetAndDisplayContext(void);
void OSi_SetExContext(void);
void OSi_DisplayExContext(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_EXCEPTION_H */
