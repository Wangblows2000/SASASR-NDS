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

extern u8 data_02113d18[];
extern u8 data_02113d64[];
extern u8 data_02113db0[];
extern UnkMutex_020e1038 data_0212ca4c[];
extern UnkSys_020e1038 data_02129724;
extern u32 data_0212ca04[];
extern u32 data_0212ca28[];

extern BOOL func_020d7340(UnkMutex_020e1038 *m);
extern void func_020d72bc(UnkMutex_020e1038 *m);
extern void func_020d72f8(UnkMutex_020e1038 *m);
extern s32 func_020e0f34(void *fp, u32 pos, s32 whence);

#pragma thumb on
static inline UnkThreadInfo_020e1038 *GetThread(void) {
    return data_02129724.info;
}

static inline void Begin(int idx) {
    if (!func_020d7340(&data_0212ca4c[idx])) {
        data_0212ca04[idx] = GetThread()->cur;
        data_0212ca28[idx] = 1;
    } else if (GetThread()->cur == data_0212ca04[idx]) {
        data_0212ca28[idx]++;
    } else {
        func_020d72bc(&data_0212ca4c[idx]);
        data_0212ca04[idx] = GetThread()->cur;
        data_0212ca28[idx] = 1;
    }
}

static inline void End(int idx) {
    if (--data_0212ca28[idx] == 0) {
        func_020d72f8(&data_0212ca4c[idx]);
    }
}

s32 func_020e1038(void *fp, u32 pos, s32 whence) {
    u8 idx;
    s32 ret;

    if (fp == data_02113d18) {
        idx = 2;
    } else if (fp == data_02113d64) {
        idx = 3;
    } else if (fp == data_02113db0) {
        idx = 4;
    } else {
        idx = 5;
    }
    Begin(idx);
    ret = func_020e0f34(fp, pos, whence);
    End(idx);
    return ret;
}
#pragma thumb reset
