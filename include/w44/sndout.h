#ifndef W44_SNDOUT_H
#define W44_SNDOUT_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0[4];
} W44Fader;

/* data_02126da0 */
typedef struct {
    u32 active;
    u32 mode;
    u8 pad8[0xc - 8];
    void *buf0;
    void *buf1;
    u32 bufSize;
    u8 pad18[4];
    u32 pos;
    u32 alarmBit;
    u32 chMask;
    u32 capMask;
    int alarm;
    u8 pad30[0x3c - 0x30];
    W44Fader fader;
    u32 autoStop;
    s32 curVol;
} W44SndOut;

extern W44SndOut data_02126da0;
extern u8 data_02126d60[];

void func_020d90d8(u32 chMask, u32 a, u32 alarmMask, u32 b);
u32 func_020d95f0(void);
void func_020d94a4(u32 flags);
void func_020d95ac(u32 old);

#ifdef __cplusplus
}
#endif

#endif
