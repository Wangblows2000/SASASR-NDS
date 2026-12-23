#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void OS_Terminate(void);

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} UnkStruct_020d4530;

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

#pragma thumb reset
