#include <nitro/types.h>

typedef struct {
    u8 pad[0x50];
    u32 myAddr;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 data_02121dd8;
BOOL func_020b93f8(u32 addr);
BOOL func_020b9420(u32 addr);

#pragma thumb on

static inline BOOL IsSelf(u32 addr) {
    BOOL r = TRUE;
    if (data_02121dd8.myAddr != 0 && addr != data_02121dd8.myAddr) {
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
    if (!IsLocal(addr) && !func_020b93f8(addr)) {
        r = FALSE;
    }
    return r;
}

BOOL func_020b9438(u32 addr) {
    BOOL r = TRUE;
    if (!IsLocalOrBroadcast(addr) && !func_020b9420(addr)) {
        r = FALSE;
    }
    return r;
}

#pragma thumb reset
