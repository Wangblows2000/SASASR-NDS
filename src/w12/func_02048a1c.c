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
void func_02048800(void (*)(u32), void *(*)(u32, u32, u32), u32, u32, u32, void (*)(u32, u32, u32));
void func_0204892c(u32, u32, u32);
void func_0204890c(void);
void func_020dda5c(void *, void *, void (*)(void), void *);
void func_020d5208(const void *, void *, u32);

void func_02048a1c(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg) {
    void *p;
    UnkStruct_02048a1c_req req;
    func_02048800(cb, heapAlloc, heapArg, d, 0xa80, func_0204892c);
    p = data_02117860.unk24;
    data_02117860.unk2c = p;
    func_020dda5c(p, p, func_0204890c, data_0211786c);
    data_02117860.unk0 = 1;
    data_02117860.b2 = 1;
    if (data_02117860.b1 && data_02117860.b2 && !data_02117860.b3) {
        req.unk0 = data_02117e20.unk8;
        func_020d5208(data_02117d80, req.mac, 6);
        data_02117860.fn20(data_02117860.unk24, 1, &req);
        data_02117860.b3 = 1;
    }
}

#pragma thumb reset
