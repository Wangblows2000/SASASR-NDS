#include <nitro/types.h>

typedef struct {
    void (*cb)(void *arg);   /* 0x00 */
    void *arg;               /* 0x04 */
    u32 _8;
    u32 frame;               /* 0x0c */
    s16 line;                /* 0x10 */
    u8 _12[0x1c - 0x12];
    u32 periodic;            /* 0x1c */
    u32 _20;
    u32 cancel;              /* 0x24 */
} UnkVAlarm_020d82ac;

typedef struct {
    u32 _0;
    u32 _4;
    u32 frame;               /* 0x08 */
    UnkVAlarm_020d82ac *head;/* 0x0c */
} UnkVQueue_020d82ac;

extern u32 data_027e0000[];
extern UnkVQueue_020d82ac data_02129a64;
void func_020d64c0(u32 mask);
void func_020d64e4(u32 mask);
s32 func_020d83c0(s32 line);
s32 func_020d838c(UnkVAlarm_020d82ac *a, s32 frame, u32 line);
void func_020d827c(UnkVAlarm_020d82ac *a);
void func_020d81ec(UnkVAlarm_020d82ac *a);
void func_020d817c(UnkVAlarm_020d82ac *a);

#define REG_DISPSTAT (*(vu16 *)0x04000004)
#define REG_VCOUNT (*(vu16 *)0x04000006)

#pragma thumb on
void func_020d82ac(void) {
    UnkVAlarm_020d82ac *a;
    u32 line;
    s32 frame;
    void (*cb)(void *);

    func_020d64c0(4);
    REG_DISPSTAT &= 0xffdf;
    *(vu32 *)((u8 *)data_027e0000 + 0x3ff8) |= 4;
    {
        u16 v = REG_DISPSTAT;
        func_020d83c0((((v >> 8) & 0xff) | ((v << 1) & 0x100)) - 1);
    }
    while ((a = data_02129a64.head) != NULL) {
        line = REG_VCOUNT;
        frame = func_020d83c0(line);
        switch (func_020d838c(a, frame, line)) {
        case 0:
            func_020d827c(a);
            line = REG_VCOUNT;
            if (a->line != line || a->frame != frame) {
                return;
            }
            func_020d64c0(4);
            REG_DISPSTAT &= 0xffdf;
            func_020d64e4(4);
        case 1:
            cb = a->cb;
            func_020d81ec(a);
            a->cb = NULL;
            if (cb != NULL) {
                cb(a->arg);
            }
            if (a->periodic == 0 || a->cancel != 0) {
                break;
            }
            a->cb = cb;
            goto reinsert;
        case 2:
            func_020d81ec(a);
        reinsert:
            a->frame = data_02129a64.frame + 1;
            func_020d817c(a);
            break;
        }
    }
}
#pragma thumb reset
