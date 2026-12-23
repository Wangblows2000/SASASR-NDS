#include <nitro/types.h>
#include "libs/MSL/common/direct_io.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/MSL/common/ansi_files.h"
#include "libs/MSL/common/buffer_io.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/wchar_io.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroWiFi/CPS/network.h"

#pragma thumb on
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

u32 fread(void *ptr, u32 size, u32 n, W192File_fread *f) {
    int idx;
    u32 ret;

    idx = 2;
    if (f != &((W192File_fread *)__files)[0]) {
        idx = 5;
    }
    W192_Begin(idx);
    ret = __fread(ptr, size, n, (UnkStream_020e0930 *)f);
    W192_End(idx);
    return ret;
}

u32 __fread(void *dst, u32 size, u32 count, UnkStream_020e0930 *f) {
    u32 n;
    u8 *oldBuf;
    u32 oldSize;
    int buffered;
    u8 *p = dst;
    u32 left;
    u32 done;

    if (fwide((UnkFile_020e49b8 *)f, 0) == 0) {
        fwide((UnkFile_020e49b8 *)f, -1);
    }
    left = size * count;
    if (left == 0 || f->err != 0 || f->mKind == 0) {
        return 0;
    }
    buffered = 1;
    if (f->mBin && f->mIo != 2) {
        buffered = 0;
    }
    if (f->sIo == 0 && (f->mOpen & 1)) {
        f->sIo = 2;
        f->avail = 0;
    }
    if (f->sIo < 2) {
        f->err = 1;
        f->avail = 0;
        return 0;
    }
    if ((f->mIo & 1) && __flush_line_buffered_output_files() != 0) {
        f->err = 1;
        f->avail = 0;
        return 0;
    }
    done = 0;
    if (left != 0 && f->sIo >= 3) {
        do {
            if (fwide((UnkFile_020e49b8 *)f, 0) == 1) {
                *(u16 *)p = *(u16 *)&f->pend[f->sIo * 2];
                done += 2;
                left -= 2;
                p += 2;
            } else {
                *p = f->pend[f->sIo + 1];
                done += 1;
                left -= 1;
                p += 1;
            }
            f->sIo--;
        } while (left != 0 && f->sIo >= 3);
        if (f->sIo == 2) {
            f->avail = f->saved;
        }
    }
    if (left != 0 && (f->avail != 0 || buffered)) {
        do {
            if (f->avail == 0) {
                int r = __load_buffer((W192File___load_buffer *)f, NULL, 0);
                if (r != 0) {
                    if (r == 1) {
                        f->err = 1;
                        f->avail = 0;
                    } else {
                        f->sIo = 0;
                        f->eof = 1;
                        f->avail = 0;
                    }
                    left = 0;
                    break;
                }
            }
            n = f->avail;
            if (n > left) {
                n = left;
            }
            memcpy(p, f->cur, n);
            p += n;
            done += n;
            left -= n;
            f->cur += n;
            f->avail -= n;
        } while (left != 0 && buffered);
    }
    if (left != 0 && !buffered) {
        int r;
        oldBuf = f->buf;
        oldSize = f->bufSize;
        f->bufSize = left;
        f->buf = p;
        r = __load_buffer((W192File___load_buffer *)f, &n, 1);
        if (r != 0) {
            if (r == 1) {
                f->err = 1;
            } else {
                f->sIo = 0;
                f->eof = 1;
            }
            f->avail = 0;
        }
        done += n;
        f->buf = oldBuf;
        f->bufSize = oldSize;
        __prep_buffer((W192File___prep_buffer *)f);
        f->avail = 0;
    }
    return done / size;
}

u32 __fwrite(const void *src, u32 size, u32 count, UnkStream_020e0b44 *f) {
    u32 n;
    u32 done;
    u8 *oldBuf;
    int buffered;
    const u8 *p = src;
    u32 left;
    u8 *nl;
    u32 oldSize;

    if (fwide((UnkFile_020e49b8 *)f, 0) == 0) {
        fwide((UnkFile_020e49b8 *)f, -1);
    }
    left = size * count;
    if (left == 0 || f->err != 0 || f->mKind == 0) {
        return 0;
    }
    buffered = 1;
    if (f->mBin && f->mIo != 2 && f->mIo != 1) {
        buffered = 0;
    }
    if (f->sIo == 0 && (f->mOpen & 2)) {
        f->sIo = 1;
        __prep_buffer((W192File___prep_buffer *)f);
    }
    if (f->sIo != 1) {
        f->err = 1;
        f->avail = 0;
        return 0;
    }
    done = 0;
    if (left != 0 && (f->cur != f->buf || buffered)) {
        f->avail = f->bufSize - (f->cur - f->buf);
        do {
            n = f->avail;
            nl = NULL;
            if (n > left) {
                n = left;
            }
            if (f->mIo == 1 && n != 0) {
                nl = __memrchr(p, '\n', n);
                if (nl != NULL) {
                    n = nl + 1 - p;
                }
            }
            if (n != 0) {
                memcpy(f->cur, p, n);
                p += n;
                left -= n;
                f->cur += n;
                f->avail -= n;
            }
            if (f->avail == 0 || nl != NULL || f->mIo == 0) {
                if (__flush_buffer((W192File___flush_buffer *)f, NULL) != 0) {
                    f->err = 1;
                    f->avail = 0;
                    left = 0;
                    break;
                }
            }
            done += n;
        } while (left != 0 && buffered);
    }
    if (left != 0 && !buffered) {
        oldBuf = f->buf;
        oldSize = f->bufSize;
        f->cur = (u8 *)p + left;
        f->buf = (u8 *)p;
        f->bufSize = left;
        if (__flush_buffer((W192File___flush_buffer *)f, &n) != 0) {
            f->err = 1;
            f->avail = 0;
        } else {
            done += n;
        }
        f->bufSize = oldSize;
        f->buf = oldBuf;
        __prep_buffer((W192File___prep_buffer *)f);
        f->avail = 0;
    }
    if (f->mIo != 2) {
        f->avail = 0;
    }
    return done / size;
}

#pragma thumb reset

