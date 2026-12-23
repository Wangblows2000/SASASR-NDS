#include <w12/sock.h>

#pragma thumb on

BOOL FS_IsAvailable(void);
void FS_Init(s32);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);
void OS_Terminate(void);
u8 *WFSi_AllocAligned(UnkStruct_02117860 *, u32, u32);
void WFSi_FreeAligned(UnkStruct_02117860 *, void *);

typedef struct {
    u8 pad0[8];
    u16 unk8;
} UnkStruct_02117e20;

typedef struct {
    u8 pad0[0x34];
    u16 unk34;
    u16 unk36;
} UnkStruct_02117ca0;

extern UnkStruct_02117e20 data_02117e20;
extern UnkStruct_02117ca0 data_02117ca0;

void WFSi_InitCommon(void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 d, u32 size, void (*f)(void *, u32, void *)) {
    u32 lock;
    if (!FS_IsAvailable()) {
        FS_Init(-1);
    }
    lock = OS_DisableInterrupts();
    if (!sWFSiWork.b0) {
        sWFSiWork.heapAlloc = heapAlloc;
        sWFSiWork.heapArg = heapArg;
        sWFSiWork.self = &sWFSiWork;
        sWFSiWork.alloc = WFSi_AllocAligned;
        sWFSiWork.free = WFSi_FreeAligned;
        sWFSiWork.unk24 = sWFSiWork.alloc(&sWFSiWork, size, 0x20);
        if (sWFSiWork.unk24 == NULL) {
            OS_Terminate();
        }
        sWFSiWork.b0 = 1;
        sWFSiWork.unk0 = 0;
        sWFSiWork.cb = cb;
        sWFSiWork.b5 = 0;
        sWFSiWork.b1 = 0;
        sWFSiWork.b2 = 0;
        sWFSiWork.b3 = 0;
        sWFSiWork.b4 = 0;
        sWFSiWork.fn20 = f;
        sWFSiWork.unk3c = d;
        data_02117e20.unk8 = 0;
        data_02117ca0.unk34 = 0;
        data_02117ca0.unk36 = 0;
    }
    OS_RestoreInterrupts(lock);
}

#pragma thumb reset
