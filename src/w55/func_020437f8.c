#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

extern u32 data_02108198;
extern UnkStruct_wlsingleton data_02117838;
void func_0204323c(UnkStruct_wlobj *p, s32 kind, u32 a, u32 b, u32 c);
void func_020436e0(void *p, u32 a, u32 size);
void func_02075730(void);
void *func_020417ec(u32 h);
void func_020d5058(const void *src, void *dst, u32 n);

UnkStruct_wlobj *func_020437f8(UnkStruct_wlobj *p, u32 a, u32 b, u32 c, u32 *cfg, u32 e) {
    u32 i;
    func_0204323c(p, 3, a, b, c);
    func_020436e0(p->sub, a, 0x2000);
    p->vt = (u32)&data_02108198;
    data_02117838.f4 = p;
    p->cfg[0] = cfg[0];
    p->cfg[1] = cfg[1];
    p->cfg[2] = cfg[2];
    p->cfg[3] = cfg[3];
    p->cfg[4] = cfg[4];
    p->f31b8 = 0;
    p->f31bc = 0;
    p->f31c0 = 0;
    p->f31b3 = 0;
    p->f31b4 = 0;
    p->f31b5 = 0;
    p->f31b2 = 0;
    p->f3330 = 0;
    p->f3334 = *(vu32 *)0x02fffc3c;
    p->f3338 = 0;
    p->f333c = 0;
    p->f3358 = 1;
    p->f31b1 = 0;
    p->f31b6 = 0;
    p->f31af = 0;
    p->f31b7 = 0;
    p->f3340 = 0;
    p->f3344 = -1;
    func_02075730();
    for (i = 0; i < 4; i++) {
        p->f3348[i] = 0;
        p->f3359[i] = 0;
        p->f3320[i] = 0;
    }
    func_020d5058(func_020417ec(p->h), p->f3284, 0x18);
    p->f329c = 0xffff;
    for (i = 0; i < 0x40; i++) {
        p->f329e[i] = 0;
    }
    p->f3370 = e;
    p->f31b0 = 1;
    return p;
}

#pragma thumb reset
