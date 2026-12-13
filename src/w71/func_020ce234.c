#include <nitro/types.h>

#pragma thumb on

typedef struct UnkGx_021294e4 {
    u16 f0;
    u16 lockId; /* 0x2 */
} UnkGx_021294e4;

typedef struct UnkGx_02113a7c {
    u32 f0;
    u32 dma; /* 0x4 */
} UnkGx_02113a7c;

extern UnkGx_021294e4 data_021294e4;
extern UnkGx_02113a7c data_02113a7c;

void func_020d01f8(void);
s32 func_020d6784(void);
void func_020d86f4(void);
void func_020d4a48(u32 dma, void *dst, u32 val, u32 size, u32 f);
void func_020d5074(u32 val, void *dst, u32 size);

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))

void func_020ce234(void) {
    REG16(0x04000304) |= 0x8000;
    REG16(0x04000304) = (REG16(0x04000304) & ~0x20e) | 0x20e;
    REG16(0x04000304) |= 1;
    func_020d01f8();
    while (data_021294e4.lockId == 0) {
        s32 id = func_020d6784();
        if (id == -3) {
            func_020d86f4();
        }
        data_021294e4.lockId = id;
    }
    REG16(0x04000004) = 0;
    REG32(0x04000000) = 0;
    if (data_02113a7c.dma != (u32)-1) {
        func_020d4a48(data_02113a7c.dma, (void *)0x04000008, 0, 0x60, 1);
        REG16(0x0400006c) = 0;
        func_020d4a48(data_02113a7c.dma, (void *)0x04001000, 0, 0x70, 1);
    } else {
        func_020d5074(0, (void *)0x04000008, 0x60);
        REG16(0x0400006c) = 0;
        func_020d5074(0, (void *)0x04001000, 0x70);
    }
    REG16(0x04000020) = 0x100;
    REG16(0x04000026) = 0x100;
    REG16(0x04000030) = 0x100;
    REG16(0x04000036) = 0x100;
    REG16(0x04001020) = 0x100;
    REG16(0x04001026) = 0x100;
    REG16(0x04001030) = 0x100;
    REG16(0x04001036) = 0x100;
}

#pragma thumb reset
