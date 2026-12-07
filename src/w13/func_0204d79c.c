#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; } UnkArgs_0204d79c;
typedef struct { u8 pad[0xc]; UnkArgs_0204d79c *fc; } UnkMsg_0204d79c;
typedef struct { u8 pad[0x334]; u32 f334; u32 f338; } UnkObj_0204d79c;
extern UnkObj_0204d79c *data_02114d7c;
void *func_0202072c(void *);
void func_0201fa24(void *, u32, u32);
void func_02020020(void *);
void func_0202069c(void *);
void func_02020714(void *, u32);
void func_0204d79c(void *o, UnkMsg_0204d79c *m) {
    UnkArgs_0204d79c *a = m->fc;
    switch (a->f0) {
    case 0xcf0756f6:
        func_0201fa24(func_0202072c(data_02114d7c), a->f4, a->f8);
        break;
    case 0xf7d08bd9:
        func_02020020(data_02114d7c);
        break;
    case 0x37e32d60:
        func_0202069c(data_02114d7c);
        break;
    case 0xf00266cb:
        func_02020714(data_02114d7c, a->f4);
        break;
    case 0xd90810f4:
        data_02114d7c->f338 = a->f4;
        break;
    case 0xaf27f4e7:
        data_02114d7c->f334 = a->f4;
        break;
    }
}
#pragma thumb reset
