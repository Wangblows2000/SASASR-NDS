#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
} UnkStruct_0208897c;

typedef struct {
    u8 pad0[0x43];
    u8 f43;
} UnkSub_0212030c;

typedef struct {
    u8 pad0[0x8];
    UnkSub_0212030c *f8;
} UnkObj_0212030c;

extern UnkObj_0212030c data_0212030c;
UnkStruct_0208897c *func_0208897c(void);
void func_0208898c(u8 a);
void func_020889a0(s32 a);
void func_020848a0(void);

void func_0208447c(u8 a) {
    s32 b;
    UnkStruct_0208897c *s = func_0208897c();
    if (s->ff5 == a) {
        return;
    }
    if (a != 0) {
        b = data_0212030c.f8->f43 != 0;
    } else {
        data_0212030c.f8->f43 = s->ff6;
        b = 0;
    }
    func_0208898c(a);
    func_020889a0(b);
    func_020848a0();
}

#pragma thumb reset
