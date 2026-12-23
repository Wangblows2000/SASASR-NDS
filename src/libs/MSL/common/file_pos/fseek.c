#include <nitro/types.h>

typedef struct {
    u8 _0[0x18];
} UnkMutex_020e1038;

typedef struct {
    u8 _0[0x6c];
    u32 cur;
} UnkThreadInfo_020e1038;

typedef struct {
    u32 _0;
    UnkThreadInfo_020e1038 *info;
} UnkSys_020e1038;

extern u8 __files[];
extern u8 data_02113d64[];
extern u8 data_02113db0[];
extern UnkMutex_020e1038 __cs[];
extern UnkSys_020e1038 OSi_ThreadInfo;
extern u32 __cs_id[];
extern u32 __cs_ref[];

extern BOOL OS_TryLockMutex(UnkMutex_020e1038 *m);
extern void OS_LockMutex(UnkMutex_020e1038 *m);
extern void OS_UnlockMutex(UnkMutex_020e1038 *m);
extern s32 _fseek(void *fp, u32 pos, s32 whence);

#pragma thumb on
static inline UnkThreadInfo_020e1038 *GetThread(void) {
    return OSi_ThreadInfo.info;
}

static inline void Begin(int idx) {
    if (!OS_TryLockMutex(&__cs[idx])) {
        __cs_id[idx] = GetThread()->cur;
        __cs_ref[idx] = 1;
    } else if (GetThread()->cur == __cs_id[idx]) {
        __cs_ref[idx]++;
    } else {
        OS_LockMutex(&__cs[idx]);
        __cs_id[idx] = GetThread()->cur;
        __cs_ref[idx] = 1;
    }
}

static inline void End(int idx) {
    if (--__cs_ref[idx] == 0) {
        OS_UnlockMutex(&__cs[idx]);
    }
}

s32 fseek(void *fp, u32 pos, s32 whence) {
    u8 idx;
    s32 ret;

    if (fp == __files) {
        idx = 2;
    } else if (fp == data_02113d64) {
        idx = 3;
    } else if (fp == data_02113db0) {
        idx = 4;
    } else {
        idx = 5;
    }
    Begin(idx);
    ret = _fseek(fp, pos, whence);
    End(idx);
    return ret;
}
#pragma thumb reset
