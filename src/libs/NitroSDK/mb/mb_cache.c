#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_cache.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkStruct_020d4530 UnkStruct_020d4530;
typedef struct UnkStruct_020d4574 UnkStruct_020d4574;

struct UnkStruct_020d4530 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

struct UnkStruct_020d4574 {
    u32 addr;
    u32 size;
    u8 *buf;
    u32 state;
};

#pragma thumb on

void MBi_InitCache(s32 p0) {
    MI_CpuFill8((void *)p0, 0, 0x70);
}

void MBi_AttachCacheBuffer(u8 *obj, u32 a, u32 b, u32 c, u32 d) {
    s32 e = OS_DisableInterrupts();
    UnkStruct_020d4530 *p = (UnkStruct_020d4530 *)(obj + 0x30);
    UnkStruct_020d4530 *end = (UnkStruct_020d4530 *)(obj + 0x70);
    for (;; p++) {
        if (p >= end) {
            OS_Terminate();
        }
        if (p->d == 0) {
            p->a = a;
            p->b = b;
            p->c = c;
            p->d = d;
            break;
        }
    }
    OS_RestoreInterrupts(e);
}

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

