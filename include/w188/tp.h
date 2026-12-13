#ifndef W188_TP_H
#define W188_TP_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* touch-panel sample */
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} W188TpSample;

typedef struct {
    s32 x0;          /* 0x1c */
    s32 xDot;        /* 0x20 */
    s32 xDotInv;     /* 0x24 */
    s32 y0;          /* 0x28 */
    s32 yDot;        /* 0x2c */
    s32 yDotInv;     /* 0x30 */
} W188TpCalib;

/* touch-panel state at data_0212b6a4 */
typedef struct {
    u16 init;                                  /* 0x00 */
    u16 _02;
    void (*cb)(u32 cmd, u32 result, u32 arg);  /* 0x04 */
    W188TpSample cur;                          /* 0x08 */
    u16 idx;                                   /* 0x10 */
    u16 freq;                                  /* 0x12 */
    W188TpSample *buf;                         /* 0x14 */
    u16 n;                                     /* 0x18 */
    u16 _1a;
    W188TpCalib calib;                         /* 0x1c */
    u16 calibOn;                               /* 0x34 */
    u16 state;                                 /* 0x36 */
    u16 err;                                   /* 0x38 */
    u16 busy;                                  /* 0x3a */
} W188TpState;

extern W188TpState data_0212b6a4;

#ifdef __cplusplus
}
#endif
#endif
