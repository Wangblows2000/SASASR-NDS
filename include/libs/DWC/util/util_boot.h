#ifndef LIBS_DWC_UTIL_UTIL_BOOT_H
#define LIBS_DWC_UTIL_UTIL_BOOT_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilMessages DWCUtilMessages;


#ifdef __cplusplus
extern "C" {
#endif

extern char *kMessageFiles_util_boot[];
extern char data_0210db14[];
extern char data_0210db24[];
extern char data_0210db38[];
extern char data_0210db4c[];
extern char data_0210db60[];
extern char data_0210db74[];
extern char data_0210db8c[];
extern char data_0210dba4[];
extern char data_0210dbbc[];
extern char data_0210dbd4[];
extern char data_0210dbec[];
extern char data_0210dc04[];
extern char data_0210dc18[];
extern DWCUtilMessages *gDWCUtilMessages;

void DWCUtilExit_StartFadeOut(void);
void DWCUtilExit_WaitFadeOut(void);
void DWCUtilBoot_Init(void);
void DWCUtilBoot_StartFadeIn(void);
void DWCUtilBoot_WaitFadeIn(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_BOOT_H */
