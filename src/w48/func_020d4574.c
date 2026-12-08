#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d5208(const void *src, void *dst, u32 len);

typedef struct {
    u32 addr;
    u32 size;
    u8 *buf;
    u32 state;
} UnkStruct_020d4574;

BOOL func_020d4574(u32 *obj, u32 addr, void *dst, u32 len) {
    BOOL ret = FALSE;
    s32 e = func_020d83fc();
    UnkStruct_020d4574 *p;
    for (p = (UnkStruct_020d4574 *)((u8 *)obj + 0x30); p < (UnkStruct_020d4574 *)((u8 *)obj + 0x70); p++) {
        if (p->state >= 2) {
            s32 off = addr - p->addr;
            if (off >= 0 && off + len <= p->size) {
                func_020d5208(p->buf + off, dst, len);
                *obj = 0;
                ret = TRUE;
                break;
            }
        }
    }
    func_020d8410(e);
    return ret;
}

#pragma thumb reset
