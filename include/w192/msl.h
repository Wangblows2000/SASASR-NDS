#ifndef W192_MSL_H
#define W192_MSL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 _0[0x18];
} W192Mutex;

typedef struct {
    u8 _0[0x6c];
    u32 cur;
} W192ThreadInfo;

typedef struct {
    u32 _0;
    W192ThreadInfo *info;
} W192Sys;

extern W192Mutex data_0212ca4c[];
extern W192Sys data_02129724;
extern u32 data_0212ca04[];
extern u32 data_0212ca28[];

BOOL func_020d7340(W192Mutex *m);
void func_020d72bc(W192Mutex *m);
void func_020d72f8(W192Mutex *m);

typedef struct {
    u32 open_mode : 2;
    u32 io_mode : 3;
    u32 buffer_mode : 2;
    u32 file_kind : 3;
    u32 file_orientation : 2;
    u32 binary_io : 1;
} W192FileModes;

typedef struct {
    u32 io_state : 3;
    u32 free_buffer : 1;
    u32 eof : 1;
    u32 error : 1;
} W192FileState;

typedef s32 (*W192IoProc)(u32 handle, u8 *buf, u32 *count, void *ref_con);

typedef struct W192File {
    u32 handle;              /* 0x00 */
    W192FileModes mode;      /* 0x04 */
    W192FileState state;     /* 0x08 */
    u8 eof;                  /* 0x0c */
    u8 error;                /* 0x0d */
    u8 _e[0x18 - 0xe];
    u32 position;            /* 0x18 */
    u8 *buffer;              /* 0x1c */
    u32 buffer_size;         /* 0x20 */
    u8 *buffer_ptr;          /* 0x24 */
    u32 buffer_len;          /* 0x28 */
    u32 buffer_alignment;    /* 0x2c */
    u32 saved_buffer_len;    /* 0x30 */
    u32 buffer_pos;          /* 0x34 */
    void *position_proc;     /* 0x38 */
    W192IoProc read_proc;    /* 0x3c */
    W192IoProc write_proc;   /* 0x40 */
    s32 (*close_proc)(u32 handle); /* 0x44 */
    void *ref_con;           /* 0x48 */
} W192File;

extern W192File data_02113d18[3];

#ifdef __cplusplus
}
#endif

#pragma thumb on
static inline W192ThreadInfo *W192_GetThread(void) {
    return data_02129724.info;
}

static inline void W192_Begin(int idx) {
    if (!func_020d7340(&data_0212ca4c[idx])) {
        data_0212ca04[idx] = W192_GetThread()->cur;
        data_0212ca28[idx] = 1;
    } else if (W192_GetThread()->cur == data_0212ca04[idx]) {
        data_0212ca28[idx]++;
    } else {
        func_020d72bc(&data_0212ca4c[idx]);
        data_0212ca04[idx] = W192_GetThread()->cur;
        data_0212ca28[idx] = 1;
    }
}

static inline void W192_End(int idx) {
    if (--data_0212ca28[idx] == 0) {
        func_020d72f8(&data_0212ca4c[idx]);
    }
}
#pragma thumb reset

#endif
