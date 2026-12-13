#include <nitro/types.h>

#pragma thumb on

typedef struct UnkFrame_020c1484 {
    void *data;
    u16 frames;
    u16 pad;
} UnkFrame_020c1484;

typedef struct UnkSeq_020c1484 {
    u16 numFrames;
    u16 loopStart;
    u32 type;
    u32 playMode;
    UnkFrame_020c1484 *frames;
} UnkSeq_020c1484;

typedef void (*UnkCb_020c1484)(u32 param, u32 idx);

typedef struct UnkCtrl_020c1484 {
    UnkFrame_020c1484 *cur;  /* 0x00 */
    UnkFrame_020c1484 *start;/* 0x04 */
    BOOL reverse;            /* 0x08 */
    BOOL active;             /* 0x0c */
    fx32 time;               /* 0x10 */
    fx32 speed;              /* 0x14 */
    u32 overridePlayMode;    /* 0x18 */
    UnkSeq_020c1484 *seq;    /* 0x1c */
    u32 cbType;              /* 0x20 */
    u32 cbParam;             /* 0x24 */
    UnkCb_020c1484 cbFunc;   /* 0x28 */
    u16 cbIdx;               /* 0x2c */
} UnkCtrl_020c1484;

fx32 func_020ce1a4(fx32 a, fx32 b);
s32 func_020e07c0(s32 x);
void func_020c13bc(UnkCtrl_020c1484 *c);

static inline BOOL IsForward(UnkCtrl_020c1484 *c) {
    return c->reverse ^ (c->speed > 0);
}

static inline BOOL FrameDone(UnkCtrl_020c1484 *c) {
    if (c->active != 0 && c->time >= (c->cur->frames << 12)) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL SeqDone(UnkCtrl_020c1484 *c) {
    UnkFrame_020c1484 *cur = c->cur;
    if (IsForward(c)) {
        if (cur >= c->seq->frames + c->seq->numFrames) return TRUE;
        else return FALSE;
    } else {
        if (cur <= c->seq->frames + c->seq->loopStart - 1) return TRUE;
        else return FALSE;
    }
}

BOOL func_020c1484(UnkCtrl_020c1484 *c, fx32 frames) {
    BOOL changed = FALSE;
    if (c->active != TRUE) {
        return changed;
    }
    c->time += func_020e07c0(func_020ce1a4(c->speed, frames));
    while (FrameDone(c)) {
        changed = TRUE;
        c->time -= c->cur->frames << 12;
        if (IsForward(c)) {
            c->cur++;
        } else {
            c->cur--;
        }
        if (SeqDone(c)) {
            func_020c13bc(c);
        }
        if (c->cur->frames != 0) {
            c->start = c->cur;
        }
        if (c->cbType != 0) {
            u16 idx = ((u32)c->cur - (u32)c->seq->frames) >> 3;
            switch (*(volatile u32 *)&c->cbType) {
            case 2:
                if (idx == c->cbIdx) {
                    c->cbFunc(c->cbParam, idx);
                }
                break;
            case 3:
                c->cbFunc(c->cbParam, idx);
                break;
            }
        }
    }
    return changed;
}

#pragma thumb reset
