#ifndef LIBS_DWC_UTIL_UTIL_INPUT_H
#define LIBS_DWC_UTIL_UTIL_INPUT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/spi/tp.h"

typedef struct DWCUtilInputState DWCUtilInputState;
typedef struct DWCUtilPoint DWCUtilPoint;
typedef struct TPData TPData;
typedef struct UnkRect_0208db08 UnkRect_0208db08;

struct DWCUtilPoint {
    /* 000 */ u16 x;
    /* 002 */ u16 y;
};

struct DWCUtilInputState {
    /* 000 */ TPData samples[5];  /* size 8: x, y, touch, validity (0 = valid); ring filled by ARM7, 4 per frame */
    /* 028 */ DWCUtilPoint point;  /* last valid point, calibrated */
    /* 02c */ DWCUtilPoint previousPoint;  /* point of the frame before */
    /* 030 */ u16 keysHeld;  /* PAD_* bits, X = 400h, Y = 800h, 2000h = debug button; no opposite directions */
    /* 032 */ u16 keysPressed;  /* new this frame */
    /* 034 */ u16 keysRepeated;  /* new, or held for 40 + 7n frames */
    /* 036 */ u16 keysReleased;
    /* 038 */ u8 isTouched : 1;
    /* 038 */ u8 isTouchPressed : 1;
    /* 038 */ u8 isTouchRepeated : 1;
    /* 038 */ u8 isTouchReleased : 1;
    /* 039 */ u8 pad_39;
};

struct UnkRect_0208db08 {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sInput_util_input[];
extern void *data_021203ac;
extern u8 data_021203b0[];

void DWCUtilInput_Init(void);
void DWCUtilInput_Shutdown(void);
void DWCUtilInput_Update(void);
void DWCUtilInput_UpdateKeys(void);
void DWCUtilInput_UpdateTouch(void);
s32 DWCUtilInput_IsKeyPressed(s32 p0);
s32 DWCUtilInput_IsKeyRepeated(s32 p0);
s32 DWCUtilInput_IsKeyReleased(s32 p0);
s32 DWCUtilInput_IsTouchHeld(u8 *p0);
s32 DWCUtilInput_IsTouchPressed(u8 *p0);
s32 DWCUtilInput_IsTouchRepeated(u8 *p0);
s32 DWCUtilInput_IsTouchReleased(u8 *p0);
BOOL DWCUtilInput_IsTouchPressedPosSize(const UnkRect_0208db08 *r);
s32 DWCUtilInput_GetTouchPoint(u8 *p0);
void DWCUtilInput_UpdateLid(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_INPUT_H */
