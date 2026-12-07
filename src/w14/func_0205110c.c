#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1309];
    u8 f1309;
    u8 pad130a[0x1330 - 0x130a];
    s32 f1330;
} UnkObj_0205110c;

typedef struct {
    u32 f0;
    UnkObj_0205110c *f4;
} UnkG_0205110c;

typedef struct {
    u8 pad0[0x14];
    u8 f14[1];
} UnkReq_0205110c;

extern UnkG_0205110c data_021189c0;
extern void *data_027e018c;
void *func_02042ec8(void *);
BOOL func_02045368(void *);
void func_020439e4(void *);
void func_02053c04(void *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_0205110c(void *unused, UnkReq_0205110c *o)
{
    UnkObj_0205110c *obj = data_021189c0.f4;
    if (obj != 0) {
        if (func_02042ec8(data_027e018c) != 0) {
            if (func_02045368(func_02042ec8(data_027e018c)))
                func_020439e4(func_02042ec8(data_027e018c));
            obj->f1330 = 2;
        } else {
            obj->f1330 = 0;
        }
        obj->f1309 = 0;
        func_02053c04(data_021189c0.f4);
        data_021189c0.f4 = 0;
        func_0206c650(o->f14, 1);
        return;
    }
    func_0206c650(o->f14, 0);
}
#pragma thumb reset
