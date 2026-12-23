#ifndef LIBS_NITROSDK_CARD_CARD_EVENT_H
#define LIBS_NITROSDK_CARD_CARD_EVENT_H

#include <nitro/types.h>
#include "base.h"

typedef struct CARDEventHook CARDEventHook;

struct CARDEventHook {
    /* 000 */ struct CARDEventHook *next;
    /* 004 */ void *arg;
    /* 008 */ void (*callback)(void *arg, u32 event, u32 param);
};

#ifdef __cplusplus
extern "C" {
#endif

extern CARDEventHook *sEventHooks_card_event;

void CARDi_NotifyEvent(u32 a, u32 b);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CARD_CARD_EVENT_H */
