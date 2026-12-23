#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void MI_CpuCopy8(const void *src, void *dst, u32 len);

typedef struct {
    u32 addr;
    u32 size;
    u8 *buf;
    u32 state;
} UnkStruct_020d4574;

BOOL MBi_ReadFromCache(u32 *obj, u32 addr, void *dst, u32 len) {
    BOOL ret = FALSE;
    s32 e = OS_DisableInterrupts();
    UnkStruct_020d4574 *p;
    for (p = (UnkStruct_020d4574 *)((u8 *)obj + 0x30); p < (UnkStruct_020d4574 *)((u8 *)obj + 0x70); p++) {
        if (p->state >= 2) {
            s32 off = addr - p->addr;
            if (off >= 0 && off + len <= p->size) {
                MI_CpuCopy8(p->buf + off, dst, len);
                *obj = 0;
                ret = TRUE;
                break;
            }
        }
    }
    OS_RestoreInterrupts(e);
    return ret;
}

#pragma thumb reset
