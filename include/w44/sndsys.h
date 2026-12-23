#ifndef W44_SNDSYS_H
#define W44_SNDSYS_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    void (*func)(void *);
    void *arg;
    u32 pad8[2];
} W44Callback;

/* sState_main (sub-objects at 0x02126384 / 0x02126394 are separate symbols) */
typedef struct {
    s8 f0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
    u32 initialized;
    W44Callback cb0;
    W44Callback cb1;
} W44SndSys;

extern W44SndSys sState_main;

/* sLocks_resource_mgr: channel / alarm allocation masks */
typedef struct {
    u32 f0;
    u32 alarmMask;
    u32 chMask;
} W44SndAlloc;

extern W44SndAlloc sLocks_resource_mgr;

#ifdef __cplusplus
}
#endif

#endif
