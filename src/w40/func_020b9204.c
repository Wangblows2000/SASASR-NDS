#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u32 f20;
    u8 pad24[0x30];
    u32 f54;
    u8 pad58[4];
    u32 f5c;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 data_02121dd8;
extern u8 data_02122150[];
extern u8 data_02122210[];
extern u8 data_02121e68[];
extern u8 data_02122090[];
void func_020b91c0(void);
void func_020d6cf4(void *p);
void func_020d6c8c(void *p);
void func_020d8054(void *p);
s32 func_020d6d1c(void *p);
void func_020d6da8(void *p);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020b8f88(u32 a);

#pragma thumb on

void func_020b9204(void) {
    u32 e;

    func_020b91c0();
    func_020d6cf4(data_02122150);
    func_020d6c8c(data_02122210);
    func_020d8054(data_02121e68);
    e = func_020d83fc();
    if (func_020d6d1c(data_02122090) == 0) {
        func_020d6da8(data_02122090);
    }
    func_020d8410(e);
    func_020d6cf4(data_02122090);
    data_02121dd8.f54 = 0;
    func_020b8f88(0);
    data_02121dd8.f20 = 0;
    data_02121dd8.f5c = 0;
}

#pragma thumb reset
