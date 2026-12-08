#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

void func_020882d4(void);
void func_0207ca58(void);
void func_020848a0(void);
void func_02084d24(void);
void func_020882bc(s32 a);
void func_020882c4(void);
void func_020851c0(void);
void func_0208e3c8(void *p, void *cb);

void func_02085084(void *cb) {
    s32 r;
    func_020882d4();
    func_0207ca58();
    data_0212030c.f4 += 6;
    r = func_020cda84(*(vu16 *)&data_0212030c.f4, 0x1d);
    if (r >= 6) {
        func_02084d24();
        return;
    }
    data_0212030c.f4 -= (u16)r;
    func_020848a0();
    func_020882bc(data_0212030c.f4 * 0x37 / 0x91);
    func_020882c4();
    func_020851c0();
    data_0212030c.f8->f38 = 0;
    func_0208e3c8(NULL, cb);
}

#pragma thumb reset
