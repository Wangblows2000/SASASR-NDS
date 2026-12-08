#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 type;      /* 0x00 */
    u8 pad1;
    u16 len;      /* 0x02 */
    u8 data[0x100]; /* 0x04 */
} UnkBlock_0207ec08;

typedef struct {
    u16 h0;                  /* 0x000 */
    UnkBlock_0207ec08 blk;   /* 0x002 */
    s16 v[5];                /* 0x106 */
    u8 f110[0x15c];          /* 0x110 */
} UnkObj_0207ec08;

typedef struct {
    u8 f0;
    u8 pad[3];
    UnkObj_0207ec08 *obj;
} UnkStruct_02120284;

extern UnkStruct_02120284 data_02120284;
extern u8 data_020fd8d4[];
void *func_0208d638(u32 size, u32 align);
void func_020d5040(u16 v, void *dst, u32 size);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d8564(void *p);
BOOL func_02077e78(void (*a)(void), void (*b)(void));
void func_020d86f4(void);
void func_0207ed20(void);
void func_0207ed2c(void);

void func_0207ec08(void) {
    UnkBlock_0207ec08 blk;
    data_02120284.obj = func_0208d638(0x26c, 4);
    data_02120284.f0 = 0;
    func_020d5040(0, &blk, sizeof(blk));
    blk.type = 0x50;
    blk.len = 0xc;
    func_020d5208(data_020fd8d4, blk.data, 0xc);
    data_02120284.obj->h0 = 3;
    data_02120284.obj->blk = blk;
    data_02120284.obj->v[0] = 1;
    data_02120284.obj->v[1] = -1;
    data_02120284.obj->v[2] = 1;
    data_02120284.obj->v[3] = -1;
    data_02120284.obj->v[4] = -1;
    func_020d8564(data_02120284.obj->f110);
    if (func_02077e78(func_0207ed20, func_0207ed2c)) {
        func_020d86f4();
    }
}

#pragma thumb reset
