#include <w12/sock.h>

#pragma thumb on
#pragma opt_propagation off

u32 func_020d83fc(void);
void func_020d8410(u32);
void func_020de654(u16, u32, u32);

static inline void freeMem(void *ptr, UnkStruct_02117860 *a) {
    a->free(a->self, ptr);
}

void func_02048bd0(void) {
    u32 lock = func_020d83fc();
    UnkStruct_02117860 *p = &data_02117860;
    if (data_02117860.b0) {
        data_02117860.unk0 = 0;
        data_02117860.cb = NULL;
        p->b0 = 0;
        if (p->b1) {
            func_020de654(p->unk3c, 0, 0);
            p->b1 = 0;
            p->unk5c8 = 0;
        }
        if (p->b2) {
            p->fn20(p->unk24, 0, NULL);
            data_02117860.unk28 = NULL;
            data_02117860.unk2c = NULL;
            p->b2 = 0;
        }
        freeMem(p->unk24, p);
    }
    func_020d8410(lock);
}

#pragma thumb reset
