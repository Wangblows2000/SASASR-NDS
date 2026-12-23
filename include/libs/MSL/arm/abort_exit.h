#ifndef LIBS_MSL_ARM_ABORT_EXIT_H
#define LIBS_MSL_ARM_ABORT_EXIT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_mutex.h"

typedef struct OSMutex OSMutex;
typedef struct UnkExit_020e0684 UnkExit_020e0684;
typedef struct W192FileModes W192FileModes;
typedef struct W192FileState W192FileState;

struct W192FileModes {
    u32 open_mode : 2;
    u32 io_mode : 3;
    u32 buffer_mode : 2;
    u32 file_kind : 3;
    u32 file_orientation : 2;
    u32 binary_io : 1;
};

struct W192FileState {
    u32 io_state : 3;
    u32 free_buffer : 1;
    u32 eof : 1;
    u32 error : 1;
};

typedef s32 (*W192IoProc)(u32 handle, u8 *buf, u32 *count, void *ref_con);

struct UnkExit_020e0684 {
    void (*stdio_exit)(void);
    u32 _4;
    s32 count;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkExit_020e0684 __console_exit;
extern void (*__atexit_funcs[])(void);
extern u32 __cs_id[];
extern u32 __cs_ref[];
extern OSMutex __cs[];

void abort(void);
void exit(s32 p0);
void __exit(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_ARM_ABORT_EXIT_H */
