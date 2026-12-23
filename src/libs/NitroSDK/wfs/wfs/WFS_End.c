#include <w12/sock.h>

#pragma thumb on
#pragma opt_propagation off

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);
void WM_SetPortCallback(u16, u32, u32);

static inline void freeMem(void *ptr, UnkStruct_02117860 *a) {
    a->free(a->self, ptr);
}

void WFS_End(void) {
    u32 lock = OS_DisableInterrupts();
    UnkStruct_02117860 *p = &sWFSiWork;
    if (sWFSiWork.b0) {
        sWFSiWork.unk0 = 0;
        sWFSiWork.cb = NULL;
        p->b0 = 0;
        if (p->b1) {
            WM_SetPortCallback(p->unk3c, 0, 0);
            p->b1 = 0;
            p->unk5c8 = 0;
        }
        if (p->b2) {
            p->fn20(p->unk24, 0, NULL);
            sWFSiWork.unk28 = NULL;
            sWFSiWork.unk2c = NULL;
            p->b2 = 0;
        }
        freeMem(p->unk24, p);
    }
    OS_RestoreInterrupts(lock);
}

#pragma thumb reset
