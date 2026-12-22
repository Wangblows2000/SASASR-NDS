#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *buf;
    u32 f4;
    u16 f8;
    u8 fa[0xa];
    u8 f14[8];
    u8 f1c;
    u8 f1d;
    u8 f1e[2];
    u8 f20[0x24];
} UnkCfg_02089994;

typedef struct {
    u8 pad0[0xf00];
    u8 ff00[0x470];
    void (*cb)(s32 a);       /* 0x1370 */
    UnkCfg_02089994 cfg;     /* 0x1374 */
    u16 f13b8;
    u8 pad13ba[0x1b88 - 0x13ba];
    u64 f1b88;               /* 0x1b88 */
    u32 f1b90;
    u8 pad1b94[0xc];
} UnkStruct_02089994;

typedef struct {
    u8 f0[4];
    u16 name[0xb];
    u16 len;
    u8 pad1c[0x38];
} UnkOwner_02089994;

extern UnkStruct_02089994 *data_02120374;
/* Next .bss word. The final free takes &data_02120374 from its own pool word, which CW
   only emits when the TU defines that global; it is defined in src/w29/func_02089abc.c
   (same original TU), so the address is spelled relative to the neighbour here. */
extern void *data_02120378[];
extern const UnkCfg_02089994 data_020fddc4;
extern u8 data_020fddba[];

void *func_0208d638(u32 size, s32 align);
void func_0208d650(void *p);
u64 func_020d7dd8(void);
s32 func_020deb58(void *work, void (*cb)(void *), s32 a);
void func_020de6e8(volatile u16 *p);
u16 func_020de938(void);
void func_020d8578(UnkOwner_02089994 *o);
void func_020d5208(const void *src, void *dst, u32 n);
BOOL func_02089a94(void);
u32 func_0208e360(s32 a, void (*cb)(void *), s32 b, s32 c);
void func_02089b5c(void *msg);
void func_02089d78(void *task);

BOOL func_02089994(void (*cb)(s32 a)) {
    UnkOwner_02089994 owner;
    u64 t;

    data_02120374 = func_0208d638(sizeof(UnkStruct_02089994), 0x20);
    data_02120374->cb = cb;
    t = func_020d7dd8();
    data_02120374->f1b88 = t;
    if (func_020deb58(*(UnkStruct_02089994 * volatile *)&data_02120374, func_02089b5c, 3) == 2) {
        do {
            func_020de6e8(&data_02120374->f13b8);
        } while (data_02120374->f13b8 != 2);
        data_02120374->cfg = data_020fddc4;
        data_02120374->cfg.buf = data_02120374->ff00;
        data_02120374->cfg.f8 = func_020de938();
        func_020d8578(&owner);
        func_020d5208(data_020fddba, data_02120374->cfg.f14, 8);
        data_02120374->cfg.f1d = 1;
        func_020d5208(owner.name, data_02120374->cfg.f20, owner.len * 2);
        if (func_02089a94()) {
            data_02120374->f1b90 = func_0208e360(0, func_02089d78, 0, 0x78);
            return TRUE;
        }
    }
    func_0208d650(&data_02120378[-1]);
    return FALSE;
}

#pragma thumb reset
