#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 buf[0x1e298];
    void *owner;   /* 0x1e298 */
    void *task;    /* 0x1e29c */
    u8 f1e2a0;
    u8 f1e2a1;
    u8 pad[2];
} UnkObj_021202b0;

typedef struct {
    u32 f0;
    void *f4;
    void *f8;
    u32 fc[3];
    u8 f18;
    u8 pad[3];
} UnkDesc_0210da6c;

extern UnkObj_021202b0 *data_021202b0;
extern UnkDesc_0210da6c data_0210da6c;
extern void *data_021202b8;
void *func_0208d638(u32 size, u32 align);
void *func_0207f268(void *p, s32 i);
u8 func_0207f1b8(void);
void func_0208b8c8(void *p, UnkDesc_0210da6c *d);
BOOL func_0208ba78(void);
void func_020d86f4(void);
void *func_0208e360(s32 a, void (*cb)(void), s32 c, s32 d);
void func_0207f3b4(void);

void func_0207f294(void *owner) {
    UnkDesc_0210da6c desc;
    data_021202b0 = func_0208d638(sizeof(UnkObj_021202b0), 0x20);
    data_021202b0->owner = owner;
    data_021202b0->f1e2a0 = 0;
    data_021202b0->f1e2a1 = 0;
    desc = data_0210da6c;
    desc.f4 = func_0207f268(data_021202b8, 0);
    desc.f8 = func_0207f268(data_021202b8, 1);
    desc.f18 = func_0207f1b8();
    func_0208b8c8(data_021202b0, &desc);
    if (!func_0208ba78()) {
        func_020d86f4();
    }
    data_021202b0->task = func_0208e360(0, func_0207f3b4, 0, 0x78);
}

#pragma thumb reset
