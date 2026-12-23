// bss: 0x02129704-0x02129708
#include <nitro/types.h>

typedef struct { u32 lockFlag; u16 ownerID; u16 extension; } UnkStruct_020d6688;

void func_020d6628(u16 id, UnkStruct_020d6688 *lockp, void (*fn)(void));
void func_020d667c(u16 id, UnkStruct_020d6688 *lockp, void (*fn)(void));
void func_020d5074(u32 data, void *dest, u32 size);
void WaitByLoop(s32 count);

#pragma thumb on

void func_020d6578(void) {
    static BOOL initialized;
    if (!initialized) {
        UnkStruct_020d6688 *lockp = (UnkStruct_020d6688 *)0x02fffff0;
        u32 *area;
        initialized = TRUE;
        lockp->lockFlag = 0;
        func_020d6628(0x7e, lockp, 0);
        while (lockp->extension != 0) {
            WaitByLoop(0x400);
        }
        area = (u32 *)0x02ffffb0;
        area[0] = 0xffffffff;
        area[1] = 0xffff0000;
        func_020d5074(0, &area[4], 0x28);
        *(volatile u16 *)0x04000204 = (u16)(*(volatile u16 *)0x04000204 | 0x800);
        *(volatile u16 *)0x04000204 |= 0x80;
        lockp = (UnkStruct_020d6688 *)&area[0x10];
        func_020d667c(0x7e, lockp, 0);
        func_020d6628(0x7f, lockp, 0);
    }
}

#pragma thumb reset
