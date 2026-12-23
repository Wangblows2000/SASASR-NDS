#ifndef LIBS_MSL_COMMON_FILE_POS_H
#define LIBS_MSL_COMMON_FILE_POS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/MSL/arm/abort_exit.h"

typedef struct UnkStruct_020e0f34 UnkStruct_020e0f34;
typedef struct W192FileModes W192FileModes;
typedef struct W192FileState W192FileState;
typedef struct W192File__ftell W192File__ftell;
typedef struct W192File_ftell W192File_ftell;

struct UnkStruct_020e0f34 {
    u32 _0;
    u32 _4_0 : 2;
    u32 kind : 3;
    u32 _4_5 : 2;
    u32 mode : 3;
    u32 _4_10 : 22;
    u32 state : 3;
    u32 _8_3 : 29;
    u8 _c;
    u8 _d;
    u8 _e[0x18 - 0xe];
    u32 _18;
    u32 _1c;
    u32 _20;
    u32 _24;
    u32 _28;
    u8 _2c[0x34 - 0x2c];
    u32 _34;
    BOOL (*cb)(u32, u32 *, s32, u32);
    u8 _3c[0x48 - 0x3c];
    u32 _48;
};

struct W192File__ftell {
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
};

struct W192File_ftell {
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
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02113d64[];
extern u8 data_02113db0[];

u32 _ftell(W192File__ftell *f);
u32 ftell(W192File_ftell *f);
s32 _fseek(UnkStruct_020e0f34 *o, u32 pos, s32 whence, ...);
s32 fseek(void *fp, u32 pos, s32 whence);
void rewind(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_FILE_POS_H */
