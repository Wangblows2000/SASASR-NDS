#include <nitro/types.h>
#include "libs/MSL/common/ansi_files.h"
#include "engine/Resource/File.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/MSL/common/file_io.h"

typedef struct W192File___flush_all W192File___flush_all;
typedef struct W192File___flush_line_buffered_output_files W192File___flush_line_buffered_output_files;

struct W192File___flush_all {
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

struct W192File___flush_line_buffered_output_files {
    u32 handle;              /* 0x00 */
    __file_modes mode;      /* 0x04 */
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

#pragma thumb on

s32 __flush_line_buffered_output_files(void) {
    s32 result = 0;
    int i = 1;
    W192File___flush_line_buffered_output_files *p = &((W192File___flush_line_buffered_output_files *)__files)[0];

    do {
        if (p->mode.file_kind != 0 && (p->mode.buffer_mode & 1) && p->state.io_state == 1) {
            if (fflush((W192File_fflush *)p) != 0) {
                result = -1;
            }
        }
        if (i < 3) {
            p = &((W192File___flush_line_buffered_output_files *)__files)[i++];
        } else {
            p = NULL;
        }
    } while (p != NULL);
    return result;
}

s32 __flush_all(void) {
    s32 result = 0;
    int i = 1;
    W192File___flush_all *p = &((W192File___flush_all *)__files)[0];

    do {
        if (p->mode.file_kind != 0) {
            if (fflush((W192File_fflush *)p) != 0) {
                result = -1;
            }
        }
        if (i < 3) {
            p = &((W192File___flush_all *)__files)[i++];
        } else {
            p = NULL;
        }
    } while (p != NULL);
    return result;
}
#pragma thumb reset

