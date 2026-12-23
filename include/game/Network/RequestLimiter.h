#ifndef GAME_NETWORK_REQUESTLIMITER_H
#define GAME_NETWORK_REQUESTLIMITER_H

#include <nitro/types.h>
#include "base.h"

typedef struct RequestLimiter RequestLimiter;

struct RequestLimiter {
    /* 000 */ u32 times[10];  /* frame of each request, 0 = free slot; expires after 4650 (18000) frames */
    /* 028 */ u8 count;
};

#ifdef __cplusplus
extern "C" {
#endif

RequestLimiter *RequestLimiter_ctor(RequestLimiter *p);
BOOL RequestLimiter_TryAdd(RequestLimiter *o);
void RequestLimiter_RemoveExpired(RequestLimiter *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_REQUESTLIMITER_H */
