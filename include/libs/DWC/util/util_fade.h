#ifndef LIBS_DWC_UTIL_UTIL_FADE_H
#define LIBS_DWC_UTIL_UTIL_FADE_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilFade DWCUtilFade;
typedef struct DWCUtilTask DWCUtilTask;
typedef struct UnkTabS_0208cca0 UnkTabS_0208cca0;
typedef struct UnkTabU_0208cca0 UnkTabU_0208cca0;
typedef struct UnkTab_020fded8 UnkTab_020fded8;

struct DWCUtilFade {
    /* 000 */ struct DWCUtilTask *task;
    /* 004 */ s16 frame;  /* 0x4 frames since the start */
    /* 006 */ u16 duration;  /* 0x6 frames */
    /* 008 */ u8 mode;  /* DWCUtilFadeMode; not set for a plain timer */
    /* 009 */ u8 isActive;
    /* 00a */ u8 pad_a[2];
};

struct UnkTab_020fded8 {
    s8 v[4];
};

struct UnkTabU_0208cca0 {
    u8 v[4];
};

struct UnkTabS_0208cca0 {
    s8 v[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkTabS_0208cca0 kEndLevels_util_fade;
extern const UnkTabU_0208cca0 kFlags_util_fade;
extern const UnkTab_020fded8 kStartLevels_util_fade;
extern u8 sFades_util_fade[];

void DWCUtilFade_Init(void);
void DWCUtilFade_Shutdown(void);
s32 DWCUtilFade_IsActive(s32 p0);
BOOL DWCUtilFade_Start(s32 dir, s32 screen, s32 plane, u16 duration);
void DWCUtilFade_Task(void *task, DWCUtilFade *f);
s32 DWCUtilFade_StartTimer(s32 p0);
void DWCUtilFade_TimerTask(s32 p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_FADE_H */
