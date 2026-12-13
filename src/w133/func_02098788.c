#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 id;
    u8 flag;
    u16 unk2;
    char *name;
    u32 unk8;
} Slot;
extern Slot data_0212061c[];

typedef struct {
    u8 pad0[0x28];
    u32 unk28;
} UnkCtx_02098788;

u8 *func_020996c0(void);
s32 func_02099778(void);
s32 func_02099718(void);
void func_020b0ca4(u32, u32);
void func_020b0cc8(u32, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_02098788(s32 key, u32 h) {
    s32 n;
    switch (key) {
    case 8:
        n = func_02099778() - 1;
        if (n < 0) {
            n = 0;
        }
        func_020b0ca4(h, n);
        break;
    case 10:
        func_020b0ca4(h, F8(0x17));
        break;
    case 0x32:
        func_020b0ca4(h, F32(0x678));
        break;
    case 0x33:
        func_020b0ca4(h, F8(0x15));
        break;
    case 0x34:
        func_020b0ca4(h, 0x5a);
        break;
    case 0x35:
        func_020b0ca4(h, 1);
        break;
    case 0x36:
        func_020b0ca4(h, func_02099718() == 2 ? F32(0x790) : 0);
        break;
    case 0x37:
        func_020b0ca4(h, F8(0x16));
        break;
    case 0x38:
        n = ((UnkCtx_02098788 *)func_020996c0())->unk28;
        func_020b0ca4(h, n);
        break;
    default:
        n = key - 100;
        if (n >= 0 && n < 0x9a && data_0212061c[n].id != 0) {
            if (data_0212061c[n].flag != 0) {
                func_020b0cc8(h, data_0212061c[n].unk8);
            } else {
                func_020b0ca4(h, *(u32 *)data_0212061c[n].unk8);
            }
        }
        break;
    }
}

#pragma thumb reset
