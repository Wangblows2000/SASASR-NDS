#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

typedef struct {
    u8 data[0x18];
    u16 mode;
} UnkMsg_0204445c;

s32 func_02092588(void);
void func_020d5058(const void *src, void *dst, u32 n);
void func_0208f87c(void *msg, u32 size);

static inline BOOL IsOn(void) {
    if (func_02092588()) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static inline void SetMode(UnkStruct_wlobj *p, u16 mode) {
    if (p->f329c != mode) {
        p->f329c = mode;
        if (p->f31b3) {
            UnkMsg_0204445c m;
            func_020d5058(p->f3284, &m, 0x18);
            m.mode = mode;
            func_0208f87c(&m, 0x1a);
        }
    }
}

void func_0204445c(UnkStruct_wlobj *p) {
    if (p->f31a8 == 4) {
        if (IsOn()) {
            SetMode(p, 2);
        } else {
            SetMode(p, 1);
        }
    } else {
        SetMode(p, 0);
    }
}

#pragma thumb reset
