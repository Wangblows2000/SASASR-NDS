#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0210f6cc {
    u32 interval;
    s32 max;
} UnkStruct_0210f6cc;

extern UnkStruct_0210f6cc ghiThrottleTimeDelay;
extern char data_0210f72c[];

typedef struct UnkStruct_0209f0f4 {
    u8 pad0[0x3c];
    s32 state;          /* 0x3c */
    u8 pad40[0x4c - 0x40];
    s32 sock;           /* 0x4c */
    s32 err;            /* 0x50 */
    u8 pad54[0x120 - 0x54];
    s32 unk120;         /* 0x120 */
    u8 pad124[0x154 - 0x124];
    s32 closed;         /* 0x154 */
    s32 throttle;       /* 0x158 */
    u32 lastTick;       /* 0x15c */
} UnkStruct_0209f0f4;

u32 current_time(void);
s32 recv(s32 sock, u8 *buf, s32 len, s32 flags);
s32 GOAGetLastError(s32 sock);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

s32 ghiDoReceive(UnkStruct_0209f0f4 *o, u8 *buf, s32 *len) {
    s32 n = *len - 1;
    u32 now;
    s32 r;
    s32 err;
    if (o->throttle != 0) {
        now = current_time();
        if (now < o->lastTick + ghiThrottleTimeDelay.interval) {
            return 1;
        }
        o->lastTick = now;
        if (n >= ghiThrottleTimeDelay.max) {
            n = ghiThrottleTimeDelay.max;
        }
    }
    r = recv(o->sock, buf, n, 0);
    if (r == -1) {
        err = GOAGetLastError(o->sock);
        if (err == -0x38) {
            o->closed = 1;
            return 2;
        }
        if (err == -6 || err == -0x1a || err == -0x4c) {
            return 1;
        }
        o->unk120 = 1;
        o->state = 5;
        o->err = err;
        o->closed = 1;
        return 3;
    }
    if (r == 0) {
        o->closed = 1;
        return 2;
    }
    buf[r] = 0;
    *len = r;
    gsDebugFormat(8, 0, 0x20, data_0210f72c, r);
    return 0;
}

#pragma thumb reset
