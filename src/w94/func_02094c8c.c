#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u32 unk10;
    u16 unk14;
    u8 unk16;
    u8 unk17;
} UnkStruct_02094c8c;

u8 *func_020996c0(void);
u32 func_020b32b8(u32);
u32 func_020b8c34(void);
BOOL func_02094c20(u32);
u16 func_0208f65c(u32);
u32 func_020ad75c(u32);
s32 func_02094eb8(s32, u32, u32, u16, u32 *, s32);
s32 func_02094e1c(void *);
u32 func_020ad76c(u32);
void func_02098b0c(s32, u32, s32, void *);

#define F64(o) (*(u64 *)(func_020996c0() + (o)))
#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

s32 func_02094c8c(s32 a0, u32 a1, UnkStruct_02094c8c *a2) {
    s32 ret = 0;
    BOOL flag;
    if (a0 == 0) {
        a1 = (u16)F32(0x678) | (F16(0x5fa) << 16);
        if (a2->unk17 != 0) {
            if (a2->unk4 == func_020b32b8(F32(0x5e0))) {
                a2->unk10 = a2->unk8;
                a2->unk14 = a2->unkE;
                flag = FALSE;
            } else {
                flag = TRUE;
            }
        } else if (func_02094c20(func_020b8c34())) {
            flag = TRUE;
        } else {
            a2->unk10 = a2->unk4;
            a2->unk14 = a2->unkC;
            flag = FALSE;
        }
        if (flag) {
            F16(0x5fa) = func_0208f65c(0x10000);
            F32(0x618) = a1;
        } else {
            u32 arr[2];
            s32 r;
            arr[0] = func_020b8c34();
            arr[1] = func_020ad75c(**(u32 **)(func_020996c0() + 4));
            r = func_02094eb8(6, a2->unk0, a2->unk4, a2->unkC, arr, 2);
            F8(0x6d9) = 0;
            if (r != 0) {
                return 2;
            }
            F32(0x618) = 0;
        }
        F8(0x610) = 0;
        F8(0x611) = 0;
        F16(0x612) = a2->unkC;
        F32(0x614) = a2->unk4;
    } else {
        F8(0x610) = 1;
        flag = TRUE;
        F8(0x611) = 0;
        F16(0x612) = 0;
        F32(0x614) = 0;
        F32(0x618) = a1;
    }
    if (flag) {
        ret = func_02094e1c(func_020996c0() + 0x610);
    } else {
        u32 h = func_020ad76c(**(u32 **)(func_020996c0() + 4));
        func_02098b0c(0, h, 0, func_020996c0() + 0x610);
        F64(0x608) = 0;
    }
    return ret;
}

#pragma thumb reset
