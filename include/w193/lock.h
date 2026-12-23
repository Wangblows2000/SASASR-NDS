#ifndef W193_LOCK_H
#define W193_LOCK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* MSL per-resource recursive locks (critical regions) */
typedef struct {
    u8 _0[0x18];
} W193Mutex;

typedef struct {
    u8 _0[0x6c];
    u32 cur;
} W193ThreadInfo;

typedef struct {
    u32 _0;
    W193ThreadInfo *info;
} W193Sys;

extern W193Sys OSi_ThreadInfo;
extern u32 __cs_id[];
extern u32 __cs_ref[];
extern W193Mutex __cs[];

extern BOOL OS_TryLockMutex(W193Mutex *m);
extern void OS_LockMutex(W193Mutex *m);
extern void OS_UnlockMutex(W193Mutex *m);

#ifdef __cplusplus
}
#endif

static inline W193ThreadInfo *W193_Thread(void) {
    return OSi_ThreadInfo.info;
}

static inline void W193_Begin(int idx) {
    if (!OS_TryLockMutex(&__cs[idx])) {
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
        OS_UnlockMutex(&__cs[idx]);
    }
}

#endif
