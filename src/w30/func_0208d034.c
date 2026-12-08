#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x638];
    void *f638;         /* 0x638 */
    u8 pad63c[0x668 - 0x63c];
    void *f668;         /* 0x668 */
    u8 pad66c[0x67c - 0x66c];
    u8 f67c;            /* 0x67c */
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *data_021203a0;
extern void func_020d752c(void *p, u32 size);
extern void func_020cf1dc(void *p, u32 off, u32 size);
extern void func_020cf220(void *p, u32 off, u32 size);

void func_0208d034(void *task, u8 *flag) {
    if (*flag == 0) {
        return;
    }
    if (flag == &data_021203a0->f67c) {
        func_020d752c(data_021203a0->f638, 0x6000);
        func_020cf1dc(data_021203a0->f638, 0, 0x6000);
    } else {
        func_020d752c(data_021203a0->f668, 0x3000);
        func_020cf220(data_021203a0->f668, 0x3000, 0x3000);
    }
    *flag = 0;
}

#pragma thumb reset
