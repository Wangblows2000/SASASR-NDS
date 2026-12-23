#ifndef LIBS_NITROSDK_OS_OS_TERMINATE_PROC_H
#define LIBS_NITROSDK_OS_OS_TERMINATE_PROC_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sExitCallback_os_terminate_proc[];

void OS_Terminate(void);
void OSi_TerminateCore(void);
void OS_Halt(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_TERMINATE_PROC_H */
