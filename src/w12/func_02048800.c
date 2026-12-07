#include <w12/sock.h>

#pragma thumb on

BOOL func_020cc69c(void);
void func_020cc680(s32);
u32 func_020d83fc(void);
void func_020d8410(u32);
void func_020d86f4(void);
u8 *func_020485e8(UnkStruct_02117860 *, u32, u32);
void func_0204861c(UnkStruct_02117860 *, void *);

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

void func_02048800(void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 d, u32 size, void (*f)(void *, u32, void *)) {
    u32 lock;
    if (!func_020cc69c()) {
        func_020cc680(-1);
    }
    lock = func_020d83fc();
    if (!data_02117860.b0) {
        data_02117860.heapAlloc = heapAlloc;
        data_02117860.heapArg = heapArg;
        data_02117860.self = &data_02117860;
        data_02117860.alloc = func_020485e8;
        data_02117860.free = func_0204861c;
        data_02117860.unk24 = data_02117860.alloc(&data_02117860, size, 0x20);
        if (data_02117860.unk24 == NULL) {
            func_020d86f4();
        }
        data_02117860.b0 = 1;
        data_02117860.unk0 = 0;
        data_02117860.cb = cb;
        data_02117860.b5 = 0;
        data_02117860.b1 = 0;
        data_02117860.b2 = 0;
        data_02117860.b3 = 0;
        data_02117860.b4 = 0;
        data_02117860.fn20 = f;
        data_02117860.unk3c = d;
        data_02117e20.unk8 = 0;
        data_02117ca0.unk34 = 0;
        data_02117ca0.unk36 = 0;
    }
    func_020d8410(lock);
}

#pragma thumb reset
