#include <nitro/types.h>

typedef struct {
    u8 pad[0x50];
    u32 myAddr;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 wfailed;
BOOL is_broadcast(u32 addr);
BOOL is_multicast(u32 addr);

#pragma thumb on

static inline BOOL IsSelf(u32 addr) {
    BOOL r = TRUE;
    if (wfailed.myAddr != 0 && addr != wfailed.myAddr) {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsLocal(u32 addr) {
    BOOL r = TRUE;
    if (!IsSelf(addr) && addr != 0x7f000001) {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsLocalOrBroadcast(u32 addr) {
    BOOL r = TRUE;
    if (!IsLocal(addr) && !is_broadcast(addr)) {
        r = FALSE;
    }
    return r;
}

BOOL ip_isme(u32 addr) {
    BOOL r = TRUE;
    if (!IsLocalOrBroadcast(addr) && !is_multicast(addr)) {
        r = FALSE;
    }
    return r;
}

#pragma thumb reset
