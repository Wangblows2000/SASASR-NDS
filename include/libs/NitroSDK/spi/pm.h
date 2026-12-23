#ifndef LIBS_NITROSDK_SPI_PM_H
#define LIBS_NITROSDK_SPI_PM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/spi/tp.h"

typedef struct CbNode_w189 CbNode_w189;
typedef struct PMSleepCallbackInfo PMSleepCallbackInfo;
typedef struct PMWork PMWork;

struct PMSleepCallbackInfo {
    /* 000 */ void (*callback)(void *arg);
    /* 004 */ void *arg;
    /* 008 */ u32 unk_8;  /* list link, used by PM only */
    /* 00c */ u32 unk_c;  /* used by PM only */
};

typedef void (*PmCb_w188)(s32, void *, void *, u32);

struct CbNode_w189 {
    void (*fn)(void *arg);
    void *arg;
    s32 key;
    struct CbNode_w189 *next;
};

#ifdef __cplusplus
extern "C" {
#endif

extern volatile u32 sWaitBusyFlags_pm;
extern PMWork sWork_pm;
extern u8 data_0212b6f0[];
extern u8 data_0212b6f8[];
extern u32 data_0212b6fc[4];
extern volatile u32 data_0212b70c;

void PMi_WaitBusy(void);
void PMi_DummyCallback(s32 p0, u8 *p1);
void PMi_CallCallbackAndUnlock(s32 p0);
void PMi_WaitVBlank(void);
void PM_Init(void);
void PMi_CommonCallback(u32 tag, u32 data, BOOL err);
s32 PMi_SendCommandWordsAsync(const u32 *words, s32 n, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg);
void PMi_SendCommandWords(const u32 *words, s32 n);
s32 PMi_SendSleepStart(u16 a, u16 b);
s32 PM_SendUtilityCommandAsync(u32 reg, u32 val, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg);
s32 PM_SendUtilityCommand(u32 reg, u32 val, u16 *data);
s32 PMi_SetLEDAsync(u32 mode, PmCb_w188 cb, void *arg);
s32 PMi_SetLED(u32 mode);
s32 PM_SetBackLightAsync(u32 a, u32 b, PmCb_w188 cb, void *arg);
s32 PM_SetBackLight(u32 a, u32 b);
void PM_ForceToPowerOffAsync(s32 p0, s32 p1);
s32 PMi_ForceToPowerOff(void);
void PM_ForceToPowerOff(void);
s32 PMi_SetAmp(s32 p0);
s32 PM_GetBackLight(BOOL *a, BOOL *b);
void PMi_SendPxiData(u32 word);
void PMi_StopDma(void);
void PM_GoSleepMode(u32 trigger, u32 logic, u16 key);
BOOL PMi_SetLCDPower(u32 mode, u32 sub, BOOL force, BOOL alt);
BOOL PM_SetLCDPower(u32 mode);
s32 PM_GetLCDPower(void);
void PMi_SendLEDPatternCommand(s32 p0);
s32 PM_GetLEDPattern(u32 *out);
void PMi_InsertList(PMSleepCallbackInfo **head, PMSleepCallbackInfo *n, s32 key, s32 mode);
void PMi_DeleteList(CbNode_w189 **head, CbNode_w189 *n);
void PMi_ExecuteList(PMSleepCallbackInfo *n);
void PM_AppendPreSleepCallback(s32 p0);
void PM_PrependPreSleepCallback(s32 p0);
void PM_AppendPostSleepCallback(s32 p0);
void PM_InsertPreSleepCallback(s32 p0, s32 p1);
void PM_DeletePreSleepCallback(s32 p0);
void PM_DeletePostSleepCallback(s32 p0);
void PMi_PrepareForPowerOff(void);
void PMi_SetDispOffCount(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SPI_PM_H */
