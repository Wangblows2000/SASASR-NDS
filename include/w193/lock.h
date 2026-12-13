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

extern W193Sys data_02129724;
extern u32 data_0212ca04[];
extern u32 data_0212ca28[];
extern W193Mutex data_0212ca4c[];

extern BOOL func_020d7340(W193Mutex *m);
extern void func_020d72bc(W193Mutex *m);
extern void func_020d72f8(W193Mutex *m);

#ifdef __cplusplus
}
#endif

static inline W193ThreadInfo *W193_Thread(void) {
    return data_02129724.info;
}

static inline void W193_Begin(int idx) {
    if (!func_020d7340(&data_0212ca4c[idx])) {
        data_0212ca04[idx] = W193_Thread()->cur;
        data_0212ca28[idx] = 1;
    } else if (W193_Thread()->cur == data_0212ca04[idx]) {
        data_0212ca28[idx]++;
    } else {
        func_020d72bc(&data_0212ca4c[idx]);
        data_0212ca04[idx] = W193_Thread()->cur;
        data_0212ca28[idx] = 1;
    }
}

static inline void W193_End(int idx) {
    if (--data_0212ca28[idx] == 0) {
        func_020d72f8(&data_0212ca4c[idx]);
    }
}

#endif
