#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vtbl;
    u32 f4;
    void *f8;
    u8 padc[0x3014 - 0xc];
    u8 thread[0x30d4 - 0x3014];
    u8 mq[0x20];
} UnkStruct_func_020433d0;

extern u8 data_0210814c[];
extern s32 data_02117834;
void func_020d6c8c(void *th);
BOOL func_020d7188(void *mq, void **msg, s32 flags);
void func_020436c4(void *heap, void *p);
void func_020d86f4(void);
void func_02038344(void *p);

UnkStruct_func_020433d0 *func_020433d0(UnkStruct_func_020433d0 *o)
{
    void *msg;
    o->vtbl = data_0210814c;
    func_020d6c8c(o->thread);
    while (func_020d7188(o->mq, &msg, 0)) {
        data_02117834--;
        func_020436c4(o->f8, msg);
    }
    if (data_02117834 != 0) {
        func_020d86f4();
    }
    func_02038344(o);
    return o;
}

#pragma thumb reset
