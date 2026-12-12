#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

void func_0204515c(void);
void func_02045184(void);
void func_020451d8(void);
void func_020451f0(void);
void func_020452cc(void);
u32 func_02091814(void);
void func_0209a390(void (*cb)(void), u32 a);
void func_0209a368(void (*cb)(void), u32 a);
void func_0209a3b8(void (*cb)(void), u32 a);
void func_020916a4(void (*cb)(void), u32 a);
void func_0209a3e0(void (*cb)(void), u32 a);
BOOL func_02044088(UnkStruct_wlobj *p);
void func_0204206c(u32 h, u8 aid);
u32 func_02043668(u32 heap, u32 size, u16 tag);
void func_0209a300(u8 aid, u32 buf, u32 size);
void func_0209a484(u8 aid, u32 t);
void func_02041fb8(u32 h, u8 aid);

void func_02045098(UnkStruct_wlobj *p, u32 aid) {
    if (aid == func_02091814()) {
        u32 i;
        func_0209a390(func_0204515c, 0);
        func_0209a368(func_02045184, 0);
        func_0209a3b8(func_020451d8, 0);
        func_020916a4(func_020451f0, 0);
        func_0209a3e0(func_020452cc, 0);
        func_02044088(p);
        for (i = 0; i < 4; i++) {
            p->f3348[i] = 0;
        }
        p->f3340 = 0;
        func_0204206c(p->h, aid);
    } else {
        p->f3320[aid] = func_02043668(p->f8, 0x400, aid + 0x32);
        func_0209a300(aid, p->f3320[aid], 0x400);
        func_0209a484(aid, 10000);
        func_02044088(p);
        func_02041fb8(p->h, aid);
    }
}

#pragma thumb reset
