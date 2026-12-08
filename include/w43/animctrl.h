#ifndef W43_ANIMCTRL_H
#define W43_ANIMCTRL_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct W43AnimFrame {
    void *data;
    u16 frames;
    u16 pad;
} W43AnimFrame;

typedef struct W43AnimSeq {
    u16 numFrames;
    u16 loopStart;
    u32 type;
    u32 playMode;
    W43AnimFrame *frames;
} W43AnimSeq;

typedef void (*W43AnimCb)(u32 param, u32 time);

typedef struct W43AnimCtrl {
    W43AnimFrame *cur;      /* 0x00 */
    W43AnimFrame *start;    /* 0x04 */
    BOOL reverse;           /* 0x08 */
    BOOL active;            /* 0x0c */
    u32 time;               /* 0x10 */
    s32 speed;              /* 0x14 */
    u32 overridePlayMode;   /* 0x18 */
    W43AnimSeq *seq;        /* 0x1c */
    u32 cbType;             /* 0x20 */
    u32 cbParam;            /* 0x24 */
    W43AnimCb cbFunc;       /* 0x28 */
    u32 cbTime;             /* 0x2c */
} W43AnimCtrl;

#ifdef __cplusplus
}
#endif

#endif
