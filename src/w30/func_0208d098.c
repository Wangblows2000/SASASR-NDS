#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x28];
    void *f28;          /* 0x28 */
    u32 f2c;            /* 0x2c */
} UnkObj_0208d098;

typedef struct {
    u8 pad0[0x610];
    UnkObj_0208d098 obj;    /* 0x610 */
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *data_021203a0;
extern void func_0208e3e0(s32 a, u32 b);
extern void *func_020ced94(void);
extern void func_020d5040(u32 v, void *dst, u32 size);
extern void func_0208d650(void *p);

void func_0208d098(UnkObj_0208d098 *o) {
    func_0208e3e0(1, o->f2c);
    if (o == &data_021203a0->obj) {
        func_020d5040(0, func_020ced94(), 0x6000);
    } else {
        func_020d5040(0, func_020ced94(), 0x3000);
    }
    func_0208d650(&o->f28);
}

#pragma thumb reset
