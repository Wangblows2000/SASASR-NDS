#include <nitro/types.h>
#include "libs/MSL/common/file_pos.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/MSL/common/ansi_files.h"
#include "libs/MSL/common/buffer_io.h"
#include "libs/MSL/common/direct_io.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroWiFi/CPS/network.h"

typedef struct UnkSys_020e1038 UnkSys_020e1038;
typedef struct UnkThreadInfo_020e1038 UnkThreadInfo_020e1038;

struct UnkThreadInfo_020e1038 {
    u8 _0[0x6c];
    u32 cur;
};

struct UnkSys_020e1038 {
    u32 _0;
    UnkThreadInfo_020e1038 *info;
};

#pragma thumb on

u32 _ftell(W192File__ftell *f) {
    u32 pos;
    u8 kind = f->mode.file_kind;
    u32 state;

    if ((u8)(kind + 0xff) > 1 || f->error) {
        errno = 0x28;
        return -1;
    }
    state = f->state.io_state;
    if (state == 0) {
        return f->position;
    }
    pos = f->buffer_pos + (f->buffer_ptr - f->buffer);
    if (state >= 3) {
        pos -= state - 2;
    }
    return pos;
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

u32 ftell(W192File_ftell *f) {
    u8 idx;
    u32 ret;

    if (f == &((W192File_ftell *)__files)[0]) {
        idx = 2;
    } else if (f == &(*(W192File_ftell *)data_02113d64)) {
        idx = 3;
    } else if (f == &(*(W192File_ftell *)data_02113db0)) {
        idx = 4;
    } else {
        idx = 5;
    }
    W192_Begin(idx);
    ret = _ftell((W192File__ftell *)f);
    W192_End(idx);
    return ret;
}

s32 _fseek(UnkStruct_020e0f34 *o, u32 pos, s32 whence, ...) {
    if ((u8)o->mode != 1 || o->_d != 0) {
        errno = 0x28;
        return -1;
    }
    if (o->state == 1 && __flush_buffer((W192File___flush_buffer *)o, 0)) {
        o->_d = 1;
        o->_28 = 0;
        errno = 0x28;
        return -1;
    }
    if (whence == 1) {
        whence = 0;
        pos += _ftell((W192File__ftell *)o);
    }
    if (whence != 2 && o->kind != 3 && (o->state == 2 || o->state == 3)) {
        if (pos >= o->_18 || pos < o->_34) {
            o->state = 0;
        } else {
            o->_24 = o->_1c + (pos - o->_34);
            o->_28 = o->_18 - pos;
            o->state = 2;
        }
    } else {
        o->state = 0;
    }
    if (o->state == 0) {
        if (o->cb != NULL && o->cb(o->_0, &pos, whence, o->_48)) {
            o->_d = 1;
            o->_28 = 0;
            errno = 0x28;
            return -1;
        }
        o->_c = 0;
        o->_18 = pos;
        o->_28 = 0;
    }
    return 0;
}

static inline UnkThreadInfo_020e1038 *GetThread(void) {
    return (*(UnkSys_020e1038 *)&OSi_ThreadInfo).info;
}

static inline void Begin(int idx) {
    if (!OS_TryLockMutex((W49MutexRaw *)&__cs[idx])) {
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
        OS_UnlockMutex((s32)&__cs[idx]);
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

void rewind(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0xd) = 0;
    fseek(p0, 0, 0);
    *(u8 *)((u8 *)p0 + 0xd) = 0;
}

#pragma thumb reset

