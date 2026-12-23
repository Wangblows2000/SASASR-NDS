#include <nitro/types.h>
#include "libs/MSL/arm/abort_exit.h"
#include "libs/MSL/common/direct_io.h"
#include "libs/MSL/common/file_io.h"
#include "libs/MSL/common/signal.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/Runtime/cplus/static_initializers.h"
#include "libs/Runtime/nitro/eabi_init.h"

#pragma thumb on

void abort(void) {
    raise(1);
    *(u32 *)((u8 *)((u8 *)&__console_exit) + 0xc) = 1;
    exit(1);
}

void exit(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&__console_exit) + 0xc);
    if (t0 == 0) {
        ((s32 (*)())__destroy_global_chain)(t0);
        s32 t1 = *(u32 *)((u8 *)((u8 *)&__console_exit) + 0x4);
        if (t1 != 0) {
            ((s32 (*)())t1)(t1);
            *(u32 *)((u8 *)((u8 *)&__console_exit) + 0x4) = 0;
        }
    }
    ((s32 (*)())__exit)(p0);
}

static inline W192ThreadInfo *W192_GetThread(void) {
    return (*(W192Sys *)&OSi_ThreadInfo).info;
}

static inline void W192_Begin(int idx) {
    if (!OS_TryLockMutex((W49MutexRaw *)&__cs[idx])) {
        __cs_id[idx] = W192_GetThread()->cur;
        __cs_ref[idx] = 1;
    } else if (W192_GetThread()->cur == __cs_id[idx]) {
        __cs_ref[idx]++;
    } else {
        OS_LockMutex(&__cs[idx]);
        __cs_id[idx] = W192_GetThread()->cur;
        __cs_ref[idx] = 1;
    }
}

static inline void W192_End(int idx) {
    if (--__cs_ref[idx] == 0) {
        OS_UnlockMutex((s32)&__cs[idx]);
    }
}

void __exit(void) {
    W192_Begin(0);
    while (__console_exit.count > 0) {
        __atexit_funcs[--__console_exit.count]();
    }
    W192_End(0);
    if (__console_exit.stdio_exit != NULL) {
        __console_exit.stdio_exit();
        __console_exit.stdio_exit = NULL;
    }
    fflush(NULL);
    _ExitProcess();
}
#pragma thumb reset

