#include <nitro/types.h>
#include "libs/MSL/common/signal.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroWiFi/CPS/network.h"

typedef struct W193Sys W193Sys;
typedef struct W193ThreadInfo W193ThreadInfo;

struct W193ThreadInfo {
    u8 _0[0x6c];
    u32 cur;
};

struct W193Sys {
    u32 _0;
    W193ThreadInfo *info;
};

/* MSL per-resource recursive locks (critical regions) */

static inline W193ThreadInfo *W193_Thread(void) {
    return (*(W193Sys *)&OSi_ThreadInfo).info;
}

static inline void W193_Begin(int idx) {
    if (!OS_TryLockMutex((W49MutexRaw *)&__cs[idx])) {
        __cs_id[idx] = W193_Thread()->cur;
        __cs_ref[idx] = 1;
    } else if (W193_Thread()->cur == __cs_id[idx]) {
        __cs_ref[idx]++;
    } else {
        OS_LockMutex(&__cs[idx]);
        __cs_id[idx] = W193_Thread()->cur;
        __cs_ref[idx] = 1;
    }
}

static inline void W193_End(int idx) {
    if (--__cs_ref[idx] == 0) {
        OS_UnlockMutex((s32)&__cs[idx]);
    }
}

#pragma thumb on

int raise(int sig) {
    SigFn_020e36e4 h;

    if (sig < 1 || sig > 7) {
        return -1;
    }
    W193_Begin(7);
    h = signal_funcs[sig - 1];
    if (h != (SigFn_020e36e4)1) {
        signal_funcs[sig - 1] = 0;
    }
    W193_End(7);
    if (h == (SigFn_020e36e4)1 || (h == 0 && sig == 1)) {
        return 0;
    }
    if (h == 0) {
        exit(0);
    }
    h(sig);
    return 0;
}

#pragma thumb reset
