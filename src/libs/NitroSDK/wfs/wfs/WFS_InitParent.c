#include <w12/sock.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u16 unk8;
} UnkStruct_02117e20;

typedef struct {
    u32 unk0;
    u8 mac[6];
} UnkStruct_02048978_req;

extern UnkStruct_02117e20 data_02117e20;
extern u8 data_02117d80[];
extern u8 data_0211786c[];
void WFSi_InitCommon(void (*)(u32), void *(*)(u32, u32, u32), u32, u32, u32, void (*)(u32, u32, u32));
void WFSi_ParentEventHandler(u32, u32, u32);
void func_020488a4(void);
void WFS_InitParentContext(void *, void *, void (*)(void), void *, u32);
BOOL WFS_AttachParentTable(void *, u32, u32);
void OS_Terminate(void);
void MI_CpuCopy8(const void *, void *, u32);

void WFS_InitParent(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 e, u32 f, u32 g) {
    void *p;
    UnkStruct_02048978_req req;
    WFSi_InitCommon(cb, heapAlloc, heapArg, d, 0xe2c, WFSi_ParentEventHandler);
    p = sWFSiWork.unk24;
    sWFSiWork.unk28 = p;
    WFS_InitParentContext(p, p, func_020488a4, data_0211786c, e);
    if (!WFS_AttachParentTable(p, f, g)) {
        OS_Terminate();
    }
    sWFSiWork.unk0 = 1;
    sWFSiWork.b2 = 1;
    if (sWFSiWork.b1 && sWFSiWork.b2 && !sWFSiWork.b3) {
        req.unk0 = data_02117e20.unk8;
        MI_CpuCopy8(data_02117d80, req.mac, 6);
        sWFSiWork.fn20(sWFSiWork.unk24, 1, &req);
        sWFSiWork.b3 = 1;
    }
}

#pragma thumb reset
