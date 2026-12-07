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
void func_02048800(void (*)(u32), void *(*)(u32, u32, u32), u32, u32, u32, void (*)(u32, u32, u32));
void func_020488a8(u32, u32, u32);
void func_020488a4(void);
void func_020dd458(void *, void *, void (*)(void), void *, u32);
BOOL func_020dde40(void *, u32, u32);
void func_020d86f4(void);
void func_020d5208(const void *, void *, u32);

void func_02048978(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 e, u32 f, u32 g) {
    void *p;
    UnkStruct_02048978_req req;
    func_02048800(cb, heapAlloc, heapArg, d, 0xe2c, func_020488a8);
    p = data_02117860.unk24;
    data_02117860.unk28 = p;
    func_020dd458(p, p, func_020488a4, data_0211786c, e);
    if (!func_020dde40(p, f, g)) {
        func_020d86f4();
    }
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
