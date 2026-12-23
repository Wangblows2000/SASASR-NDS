#ifndef W187_SNDALARM_H
#define W187_SNDALARM_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 a;
    u32 b;
    u8 cnt;
} W187SndAlarm;

extern W187SndAlarm sCallbackTable_snd_alarm[8];

#ifdef __cplusplus
}
#endif
#endif
