#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

static inline u32 OS_VCOUNT(void) { return *(vu32 *)0x02fffc3c; }

s32 func_020434ac(UnkStruct_wlobj *p);
void func_02042434(u32 h, UnkStruct_wlobj *p);
void func_02044dd8(UnkStruct_wlobj *p);
BOOL func_0209a0c0(u8 aid);
BOOL func_0209a130(u8 aid, u32 *data, u32 size);
void func_02044f34(UnkStruct_wlobj *p);
void func_02091088(void);
BOOL func_02044088(UnkStruct_wlobj *p);
void func_02044104(UnkStruct_wlobj *p);

void func_02043fb8(UnkStruct_wlobj *p) {
    if (func_020434ac(p) == 7) {
        UnkStruct_wlpeer *o;
        u32 i;
        if (p->f3334 + 4u <= OS_VCOUNT()) {
            p->f3334 = OS_VCOUNT();
            func_02042434(p->h, p);
        }
        func_02044dd8(p);
        for (i = 0; i < 4; i++) {
            o = p->f3360[i];
            if (o) {
                s32 bit = 1 << i;
                if (!(o->f12 & bit) && (p->f3340 & bit) && func_0209a0c0(i)) {
                    o->f12 |= bit;
                    p->f3358 = 0;
                    if (!func_0209a130(i, &o->f14, o->f14 >> 16)) {
                        o->f12 &= ~bit;
                    }
                }
            }
        }
        func_02044f34(p);
    }
    if (p->f31b3) {
        func_02091088();
    }
    if (func_02044088(p)) {
        func_02044104(p);
    }
}

#pragma thumb reset
