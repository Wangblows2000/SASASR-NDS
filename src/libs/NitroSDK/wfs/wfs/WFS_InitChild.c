#include <w12/sock.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u16 unk8;
} UnkStruct_02117e20;

typedef struct {
    u32 unk0;
    u8 mac[6];
} UnkStruct_02048a1c_req;

extern UnkStruct_02117e20 data_02117e20;
extern u8 data_02117d80[];
extern u8 data_0211786c[];
void WFSi_InitCommon(void (*)(u32), void *(*)(u32, u32, u32), u32, u32, u32, void (*)(u32, u32, u32));
void WFSi_ChildEventHandler(u32, u32, u32);
void WFSi_ChildReadyCallback(void);
void WFS_InitChildContext(void *, void *, void (*)(void), void *);
void MI_CpuCopy8(const void *, void *, u32);

void WFS_InitChild(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg) {
    void *p;
    UnkStruct_02048a1c_req req;
    WFSi_InitCommon(cb, heapAlloc, heapArg, d, 0xa80, WFSi_ChildEventHandler);
    p = sWFSiWork.unk24;
    sWFSiWork.unk2c = p;
    WFS_InitChildContext(p, p, WFSi_ChildReadyCallback, data_0211786c);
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
