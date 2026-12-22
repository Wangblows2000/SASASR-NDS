#include <nitro/types.h>

typedef struct {
    u8 *buf0;
    u8 *buf1;
    u32 f8;
    u8 *buf2;
    u8 *buf3;
    u16 dma;
    u8 pad16[0xcc - 0x16];
    u32 tabA[16];
    u32 tabB[16];
    u32 f14c;
    u16 f150;
} UnkWork_020ddf6c;

typedef struct {
    vu16 initialized;
    u16 pad2;
    UnkWork_020ddf6c *work;
} UnkState_020ddf6c;

extern UnkState_020ddf6c data_0212b748;
extern u8 data_0212b760[];
extern u8 data_0212b780[];
typedef struct {
    u16 f0;
    u8 pad2[0xfe];
} UnkMsg_020ddf6c;

extern UnkMsg_020ddf6c data_0212b800[];

u32 func_020d83fc(void);
void func_020d8410(u32 e);
BOOL func_020d79e0(void *p);
void func_020d87bc(void);
BOOL func_020d88b8(u32 tag, u32 flag);
void func_020d74f4(void *p, u32 size);
void func_020d4a48(u32 dma, void *dst, u32 val, u32 size, BOOL flag);
void func_020de564(void);
void func_020d7118(void *queue, void *msgs, s32 n);
void func_020d7510(void *p, u32 size);
s32 func_020d712c(void *queue, void *msg, s32 flags);
void func_020d886c(u32 tag, void (*cb)(void));
void func_020de2c4(void);

#pragma thumb on
#pragma opt_rotateloops off
#pragma opt_common_subs off
s32 func_020ddf6c(void *buf, u16 dma, u32 size)
{
    u32 e;
    int i;

    e = func_020d83fc();
    if (data_0212b748.initialized != 0) {
        func_020d8410(e);
        return 3;
    }
    if (buf == NULL) {
        func_020d8410(e);
        return 6;
    }
    if (func_020d79e0(buf)) {
        func_020d8410(e);
        return 6;
    }
    if (dma > 3) {
        func_020d8410(e);
        return 6;
    }
    if ((u32)buf & 0x1f) {
        func_020d8410(e);
        return 6;
    }
    func_020d87bc();
    if (!func_020d88b8(10, 1)) {
        func_020d8410(e);
        return 4;
    }
    func_020d74f4(buf, size);
    func_020d4a48(dma, buf, 0, size, 1);
    data_0212b748.work = (UnkWork_020ddf6c *)buf;
    ((UnkWork_020ddf6c *)buf)->buf0 = (u8 *)buf + 0x200;
    data_0212b748.work->buf1 = data_0212b748.work->buf0 + 0x300;
    data_0212b748.work->buf2 = data_0212b748.work->buf1 + 0x800;
    data_0212b748.work->buf3 = data_0212b748.work->buf2 + 0x100;
    func_020de564();
    data_0212b748.work->dma = dma;
    data_0212b748.work->f14c = 0;
    data_0212b748.work->f150 = 0;
    for (i = 0; i < 16; i++) {
        data_0212b748.work->tabA[i] = 0;
        data_0212b748.work->tabB[i] = 0;
    }
    func_020d7118(data_0212b760, data_0212b780, 10);
    for (i = 0; i < 10; i++) {
        data_0212b800[i].f0 = 0x8000;
        func_020d7510(&data_0212b800[i], 2);
        func_020d712c(data_0212b760, &data_0212b800[i], 1);
    }
    func_020d886c(10, func_020de2c4);
    data_0212b748.initialized = 1;
    func_020d8410(e);
    return 0;
}
#pragma thumb reset
