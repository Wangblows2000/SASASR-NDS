#include <nitro/types.h>
#include <w1/handle.h>

typedef struct {
    u8 pad0[0x18];
    u32 texAddr;    /* 0x18 */
    u32 plttAddr;   /* 0x1c */
} Tex_0203c4e0;

typedef struct {
    Tex_0203c4e0 *tex;  /* 0x00 */
    u32 dlSize;         /* 0x04 */
    u32 *buf;           /* 0x08 */
    u8 *curCmd;         /* 0x0c */
    u32 *curParam;      /* 0x10 */
    u32 *bottom;        /* 0x14 */
} UnkStruct_021151c8;

extern char data_02107efc[];
extern char data_02107f04[];
extern UnkStruct_021151c8 data_021151c8;
extern u8 data_021151d4[];

u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);
Tex_0203c4e0 *func_0203a4d0(UnkStruct_Handle4 a, const char *b, u32 c, u32 d, u32 e);
void func_0203a870(Tex_0203c4e0 *p, u32 texKey, u32 plttKey);
void *func_02038338(u32 size);
void func_020ce59c(void *dl, u32 *buf, u32 size);
void func_020ce75c(void *dl, s32 fmt, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u32 addr);
void func_020ce7ac(void *dl, u32 addr, s32 fmt);
void func_020ce7d4(void *dl, s32 prim);
void func_020ce6b8(void *dl, fx32 s, fx32 t);
void func_020ce6e4(void *dl, fx32 x, fx32 y, fx32 z);
void func_020ce738(void *dl, fx32 x, fx32 y);
void func_020ce7ec(void *dl);
u32 func_020ce5ac(void *dl);
void func_020d752c(const void *p, u32 size);

#pragma thumb on

void func_0203c4e0(void)
{
    UnkStruct_Handle4 h;
    s32 id;

    *(s32 *)&id = -1;   /* address-taken: keeps its (dead) stack slot */
    h.v = func_0203b000(&h, data_02107efc);
    data_021151c8.tex = func_0203a4d0(h, data_02107f04, 6, 0, id);
    func_0203a870(data_021151c8.tex, 0, 0);
    data_021151c8.buf = func_02038338(0x200);
    func_020ce59c(data_021151d4, data_021151c8.buf, 0x200);
    func_020ce75c(data_021151d4, 6, 1, 2, 2, 0, 0, 0, data_021151c8.tex->texAddr);
    func_020ce7ac(data_021151d4, data_021151c8.tex->plttAddr, 6);
    func_020ce7d4(data_021151d4, 1);
    func_020ce6b8(data_021151d4, 0, 0);
    func_020ce6e4(data_021151d4, -0x1000, 0x80, -0x1000);
    func_020ce6b8(data_021151d4, 0x20000, 0);
    func_020ce738(data_021151d4, 0x1000, -0x1000);
    func_020ce6b8(data_021151d4, 0x20000, 0x20000);
    func_020ce738(data_021151d4, 0x1000, 0x1000);
    func_020ce6b8(data_021151d4, 0, 0x20000);
    func_020ce738(data_021151d4, -0x1000, 0x1000);
    func_020ce7ec(data_021151d4);
    data_021151c8.dlSize = func_020ce5ac(data_021151d4);
    func_020d752c(data_021151c8.bottom, data_021151c8.dlSize);
}

#pragma thumb reset
