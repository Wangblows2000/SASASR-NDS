#ifndef LIBS_DWC_AUTH_DWC_AUTH_ITEMS_H
#define LIBS_DWC_AUTH_DWC_AUTH_ITEMS_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCWiFiInfo DWCWiFiInfo;

#define DWC_AUTH_CODE_USER_CREATED 20002
#define DWC_AUTH_CODE_BAD_NICKNAME 20040
#define DWC_AUTH_CODE_DEFAULT      20100
#define DWC_AUTH_CODE_PARSE_ERROR  20101
#define DWC_AUTH_CODE_ID_REFUSED   20104
#define DWC_AUTH_CODE_ID_REPLACED  20108

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210c248[];
extern char data_0210c250[];
extern char data_0210c258[];
extern char data_0210c260[];
extern char data_0210c26c[];
extern char data_0210c288[];
extern char data_0210c298[];
extern char data_0210c2a4[];
extern char data_0210c2ac[];
extern char data_0210c2b4[];
extern char data_0210c2bc[];
extern char data_0210c2c4[];
extern char data_0210c2cc[];
extern char data_0210c2d4[];
extern char data_0210c2dc[];
extern char data_0210c2e4[];
extern char data_0210c2ec[];
extern char data_0210c2f4[];
extern char data_0210c2fc[];
extern char data_0210c304[];
extern char data_0210c30c[];
extern char data_0210c314[];
extern char data_0210c32c[];
extern char data_0210c338[];

void DWCi_Auth_GetConsoleInfo(void *a);
BOOL DWCi_Auth_MakeConsoleInfo(char *out, DWCWiFiInfo *in);
BOOL DWCi_Auth_AddConsoleItems(void *ctx, char *in, s32 mode);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AUTH_DWC_AUTH_ITEMS_H */
