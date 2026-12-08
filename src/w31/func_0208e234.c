#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

void *func_0208d638(u32 size, u32 align);
u32 func_0208cb28(s32 n, void *buf, u32 size);
u32 func_0208cb0c(s32 n);
u32 func_0208dc9c(void);
void func_0208dd1c(u32, void *);
void func_0208dd10(u32, void *);
extern UnkStruct_02120404 *data_02120404;
extern u8 data_020fdef0[];

void func_0208e234(void) {
    s32 i;
    data_02120404 = func_0208d638(0x80, 4);
    for (i = 0; i < 2; i++) {
        s32 n = data_020fdef0[i];
        data_02120404[i].unk34 = n;
        data_02120404[i].unk3C = func_0208d638(n * 0x14, 4);
        data_02120404[i].unk0 = func_0208cb28(n, data_02120404[i].unk3C, 0x14);
        data_02120404[i].unk4 = func_0208cb0c(n);
        data_02120404[i].unk8 = func_0208dc9c();
        data_02120404[i].unk1C = 0;
        data_02120404[i].unk30 = 0xff;
        func_0208dd1c(data_02120404[i].unk8, &data_02120404[i].unkC);
        func_0208dd10(data_02120404[i].unk8, &data_02120404[i].unk20);
        data_02120404[i].unk38 = 1;
    }
}

#pragma thumb reset
