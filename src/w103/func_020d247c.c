#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0xc4];
    u8 fc4[0x20];
    u8 fe4[0x597 - 0xe4];
    u8 f597;
    u8 f598;
    u8 f599;
    u8 pad59a[0x5a4 - 0x59a];
    u8 blk[0x14];
    u8 *file;
    u8 *buf;
    u8 pad5c0[6];
    u16 f5c6;
    u8 pad5c8[2];
    u8 active;
    u8 pad5cb;
    u8 *f5cc;
    u8 *f5d0;
} UnkEnt_020d247c;

typedef struct {
    u8 pad0[0x1300];
    u8 f1300[0x1524 - 0x1300];
    u8 num;
    u8 pad1525[0x1788 - 0x1525];
    UnkEnt_020d247c ent[16];
    u8 pad[0x74e0 - 0x1788 - 16 * 0x5d4];
    u8 f74e0[0x800];
    u8 f7ce0[4];
} UnkWork_020d247c;

extern UnkWork_020d247c *data_02129600;
extern u8 data_02129548;

u32 func_020d83fc(void);
void func_020d8410(u32 e);
BOOL func_020d44e0(void);
void func_020d2640(void *ent, void *buf);
void func_020d5208(const void *src, void *dst, u32 n);
BOOL func_020d2788(void *info, void *hdr);
void func_020d29fc(void *a, void *file, void *b);
void func_020d2b94(void *a);
BOOL func_020d46f4(void);
void func_020d4708(void *a);
void func_020d4698(void *a, u32 n);

BOOL func_020d247c(u8 *file, u8 *buf) {
    u8 idx = 0xff;
    u32 irq;
    u8 i;
    UnkWork_020d247c *w;
    UnkEnt_020d247c *ents;

    irq = func_020d83fc();
    if (!func_020d44e0()) {
        func_020d8410(irq);
        return FALSE;
    }
    w = data_02129600;
    if (w->num + 1 > 16) {
        func_020d8410(irq);
        return FALSE;
    }
    for (i = 0; i < 16; i++) {
        if (w->ent[i].file == file) {
            func_020d8410(irq);
            return FALSE;
        }
        if (w->ent[i].active == 0) {
            idx = i;
            break;
        }
    }
    if (i == 16) {
        func_020d8410(irq);
        return FALSE;
    }
    w->ent[idx].file = file;
    ents = data_02129600->ent;
    func_020d2640(&ents[idx], buf);
    func_020d5208(file + 0x1c, ents[idx].fc4, 0x20);
    if (!func_020d2788(data_02129600->ent[idx].blk, &ents[idx])) {
        func_020d8410(irq);
        return FALSE;
    }
    func_020d29fc(data_02129600->ent[idx].fe4, file, data_02129600->f1300);
    data_02129600->ent[idx].f599 = idx;
    func_020d2b94(data_02129600->ent[idx].fe4);
    data_02129600->ent[idx].f597 = data_02129548++;
    data_02129600->ent[idx].f5c6 = 1;
    data_02129600->ent[idx].buf = buf;
    data_02129600->ent[idx].f5cc = buf + 0x1e8;
    data_02129600->ent[idx].f5d0 = buf + 0x258;
    if (*(u32 *)(data_02129600->ent[idx].f5cc + 0x6c) != 0 && !func_020d46f4()) {
        func_020d4708(data_02129600->f7ce0);
        func_020d4698(data_02129600->f74e0, 0x800);
    }
    data_02129600->ent[idx].active = 1;
    data_02129600->num++;
    func_020d8410(irq);
    return TRUE;
}

#pragma thumb reset
