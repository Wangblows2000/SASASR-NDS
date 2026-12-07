#include <nitro/types.h>

typedef struct {
    u8 pad0[0x798];
    s32 f798;
} UnkStruct_02031e94;

extern void *data_027e018c;

void *func_02043154(void *);
s32 func_020427c0(void *);
s32 func_02042800(void *);
u8 func_02041f94(void *);
void func_02042828(void *, s32);
void func_020d5208(const void *, void *, u32);
void func_020431e4(void *, void *, s32, s32);
void func_0204290c(void *, s32);

#pragma thumb on
void func_02031e94(UnkStruct_02031e94 *o, s32 t)
{
    u8 buf[8];
    if (t <= 0) {
        t = func_020427c0(func_02043154(data_027e018c));
        t += func_02042800(func_02043154(data_027e018c));
        if (t < 10) {
            t = 10;
        }
        if (t > 240) {
            t = 240;
        }
        t += 180;
    }
    buf[0] = 5;
    buf[1] = func_02041f94(func_02043154(data_027e018c));
    o->f798 = t + *(s32 *)0x02fffc3c;
    func_02042828(func_02043154(data_027e018c), o->f798);
    func_020d5208(&o->f798, &buf[2], 4);
    func_020431e4(data_027e018c, buf, 6, -1);
    func_0204290c(func_02043154(data_027e018c), 0xcb);
}
#pragma thumb reset
