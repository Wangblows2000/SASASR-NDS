#include <nitro/types.h>

typedef struct {
    s32 fd;
    s16 events;
    s16 revents;
} UnkStruct_PollFd;

s32 func_020b869c(s32 fd);
void func_020d6ec8(u32 ms);

#pragma thumb on

s32 func_020b8ed8(UnkStruct_PollFd *fds, u32 nfds, s64 timeout) {
    BOOL hasTimeout;
    s32 n;
    u32 i;
    UnkStruct_PollFd *p;

    if (nfds == 0 || fds == NULL) {
        return 0;
    }
    hasTimeout = (timeout != -1) ? TRUE : FALSE;
    for (;;) {
        p = fds;
        n = 0;
        for (i = 0; i < nfds; i++) {
            s32 ev = p->events | 0xe0;
            s32 r = func_020b869c(p->fd) & ev;
            if (r != 0) {
                n++;
            }
            p->revents = r;
            p++;
        }
        if (n > 0) {
            break;
        }
        if (hasTimeout && timeout <= 0) {
            break;
        }
        func_020d6ec8(1);
        timeout -= 0x20b;
    }
    return n;
}

#pragma thumb reset
