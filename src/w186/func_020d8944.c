#include <nitro/types.h>

typedef struct {
    u32 tag : 5;
    u32 err : 1;
    u32 data : 26;
} UnkPxiMsg;

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);

extern PxiCb data_02129aa0[32];
u32 func_020d83fc(void);
u32 func_020d8410(u32 e);

static inline s32 PxiRecv(UnkPxiMsg *m) {
    u32 e;
    if (*(vu16 *)0x04000184 & 0x4000) {
        *(vu16 *)0x04000184 |= 0xc000;
        return -3;
    }
    e = func_020d83fc();
    if (*(vu16 *)0x04000184 & 0x100) {
        func_020d8410(e);
        return -4;
    }
    *(u32 *)m = *(vu32 *)0x04100000;
    func_020d8410(e);
    return 0;
}

static inline s32 PxiSend(u32 m) {
    u32 e;
    if (*(vu16 *)0x04000184 & 0x4000) {
        *(vu16 *)0x04000184 |= 0xc000;
        return -1;
    }
    e = func_020d83fc();
    if (*(vu16 *)0x04000184 & 2) {
        func_020d8410(e);
        return -2;
    }
    *(vu32 *)0x04000188 = m;
    func_020d8410(e);
    return 0;
}

#pragma thumb on
void func_020d8944(void) {
    UnkPxiMsg m;
    for (;;) {
        s32 r = PxiRecv(&m);
        u32 tag;
        PxiCb cb;
        if (r == -4) {
            break;
        }
        if (r == -3) {
            continue;
        }
        tag = m.tag;
        if (tag == 0) {
            continue;
        }
        cb = data_02129aa0[tag];
        if (cb) {
            cb(tag, m.data, m.err);
        } else if (!m.err) {
            m.err = 1;
            PxiSend(*(u32 *)&m);
        }
    }
}
#pragma thumb reset
