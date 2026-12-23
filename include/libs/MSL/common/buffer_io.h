#ifndef LIBS_MSL_COMMON_BUFFER_IO_H
#define LIBS_MSL_COMMON_BUFFER_IO_H

#include <nitro/types.h>
#include "base.h"
#include "libs/MSL/arm/abort_exit.h"

typedef struct W192FileModes W192FileModes;
typedef struct W192FileState W192FileState;
typedef struct W192File___flush_buffer W192File___flush_buffer;
typedef struct W192File___load_buffer W192File___load_buffer;
typedef struct W192File___prep_buffer W192File___prep_buffer;

struct W192File___flush_buffer {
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

struct W192File___load_buffer {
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

struct W192File___prep_buffer {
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

void __convert_from_newlines(void);
void __convert_to_newlines(void);
void __prep_buffer(W192File___prep_buffer *f);
s32 __load_buffer(W192File___load_buffer *f, u32 *loaded, s32 alignment);
s32 __flush_buffer(W192File___flush_buffer *f, u32 *flushed);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_BUFFER_IO_H */
