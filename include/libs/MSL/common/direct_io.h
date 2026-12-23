#ifndef LIBS_MSL_COMMON_DIRECT_IO_H
#define LIBS_MSL_COMMON_DIRECT_IO_H

#include <nitro/types.h>
#include "base.h"
#include "libs/MSL/arm/abort_exit.h"

typedef struct UnkStream_020e0930 UnkStream_020e0930;
typedef struct UnkStream_020e0b44 UnkStream_020e0b44;
typedef struct W192FileModes W192FileModes;
typedef struct W192FileState W192FileState;
typedef struct W192File_fread W192File_fread;
typedef struct W192Sys W192Sys;
typedef struct W192ThreadInfo W192ThreadInfo;

struct W192ThreadInfo {
    u8 _0[0x6c];
    u32 cur;
};

struct W192Sys {
    u32 _0;
    W192ThreadInfo *info;
};

struct UnkStream_020e0930 {
    u32 f00;          /* 0x00 */
    u32 m0 : 2;       /* 0x04 */
    u32 mOpen : 3;
    u32 mIo : 2;
    u32 mKind : 3;
    u32 m10 : 2;
    u32 mBin : 1;
    u32 mRest : 19;
    u32 sIo : 3;      /* 0x08 */
    u32 sRest : 29;
    u8 eof;           /* 0x0c */
    u8 err;           /* 0x0d */
    u8 pend[2];       /* 0x0e */
    u8 pad10[0x1c - 0x10];
    u8 *buf;          /* 0x1c */
    u32 bufSize;      /* 0x20 */
    u8 *cur;          /* 0x24 */
    u32 avail;        /* 0x28 */
    u32 f2c;          /* 0x2c */
    u32 saved;        /* 0x30 */
};

struct UnkStream_020e0b44 {
    u32 f00;          /* 0x00 */
    u32 m0 : 2;       /* 0x04 */
    u32 mOpen : 3;
    u32 mIo : 2;
    u32 mKind : 3;
    u32 m10 : 2;
    u32 mBin : 1;
    u32 mRest : 19;
    u32 sIo : 3;      /* 0x08 */
    u32 sRest : 29;
    u8 eof;           /* 0x0c */
    u8 err;           /* 0x0d */
    u8 pend[2];       /* 0x0e */
    u8 pad10[0x1c - 0x10];
    u8 *buf;          /* 0x1c */
    u32 bufSize;      /* 0x20 */
    u8 *cur;          /* 0x24 */
    u32 avail;        /* 0x28 */
    u32 f2c;          /* 0x2c */
    u32 saved;        /* 0x30 */
};

struct W192File_fread {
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

u32 fread(void *ptr, u32 size, u32 n, W192File_fread *f);
u32 __fread(void *dst, u32 size, u32 count, UnkStream_020e0930 *f);
u32 __fwrite(const void *src, u32 size, u32 count, UnkStream_020e0b44 *f);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_DIRECT_IO_H */
