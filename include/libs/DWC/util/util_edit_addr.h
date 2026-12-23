#ifndef LIBS_DWC_UTIL_UTIL_EDIT_ADDR_H
#define LIBS_DWC_UTIL_UTIL_EDIT_ADDR_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilEditTextWork DWCUtilEditTextWork;
typedef struct UnkBytes4_020fda38 UnkBytes4_020fda38;
typedef struct UnkBytes5_020fda4c UnkBytes5_020fda4c;
typedef struct UnkFns_0210de84 UnkFns_0210de84;
typedef struct UnkPos_020837dc UnkPos_020837dc;
typedef struct UnkTab_0210de98 UnkTab_0210de98;

struct UnkPos_020837dc {
    u16 x;
    u16 y;
    u16 w;
};

struct UnkFns_0210de84 {
    void (*fn[5])(u8 *buf);
};

struct UnkBytes5_020fda4c {
    u8 b[5];
};

struct UnkBytes4_020fda38 {
    u8 b[4];
};

struct UnkTab_0210de98 {
    void (*fn[5])(u8 *);
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkBytes4_020fda38 data_020fda38;
extern u8 kDigitX_util_edit_addr[];
extern UnkBytes5_020fda4c kTitles_util_edit_addr;
extern UnkPos_020837dc kDigitPosition_util_edit_addr;
extern UnkFns_0210de84 kGetters_util_edit_addr;
extern UnkTab_0210de98 kSetters_util_edit_addr;
extern u8 data_0210deac[];
extern u8 data_0210deb0[];
extern u8 data_0210dec4[];
extern u8 data_0210dedc[];
extern u8 data_0210def4[];
extern u8 data_0210df0c[];
extern DWCUtilEditTextWork *sWork_util_edit_addr;

void DWCUtilEditAddr_Init(void);
void DWCUtilEditAddr_LoadGraphics(void);
void DWCUtilEditAddr_StartFadeIn(void);
void DWCUtilEditAddr_OpenKeypad(void);
void DWCUtilEditAddr_WaitKeypadOpen(void);
void DWCUtilEditAddr_Main(void);
void DWCUtilEditAddr_HandleKey(void);
BOOL DWCUtilEditAddr_IsOctetFull(s32 n);
void DWCUtilEditAddr_unk_020836c8(void);
void DWCUtilEditAddr_BeginClose(void);
void DWCUtilEditAddr_CloseKeypad(void);
void DWCUtilEditAddr_WaitKeypadClosed(void);
void DWCUtilEditAddr_Exit(void);
void DWCUtilEditAddr_DrawDigits(void);
void DWCUtilEditAddr_SetCursorPosition(void);
void DWCUtilEditAddr_WaitConfirmResult(void);
void DWCUtilEditAddr_WaitConfirmClosed(void);
void DWCUtilEditAddr_StripLeadingZeros(void);
BOOL DWCUtilEditAddr_IsAddressValid(void);
void DWCUtilEditAddr_WaitMessageResult(void);
void DWCUtilEditAddr_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_EDIT_ADDR_H */
