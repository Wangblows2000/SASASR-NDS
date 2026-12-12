#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u32 pad : 12;
    u32 mask : 4;
    u32 size : 16;
} UnkMsg_020484d0;

void func_02047ff8(void);
void *func_02043720(void *heap, u32 size);
void func_02043748(void *heap, void *ptr);
void func_020d5208(const void *src, void *dst, u32 n);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
u32 func_020df19c(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);

BOOL func_020484d0(UnkStruct_wlhost *p, UnkMsg_020484d0 *m, u32 flag) {
    void *buf = func_02043720(p->sub, m->size);
    u32 r;
    if (buf == 0) {
        return FALSE;
    }
    func_020d5208(m, buf, m->size);
    if (!flag) {
        u32 en = func_020d83fc();
        p->f31b8++;
        func_020d8410(en);
    }
    {
        u16 mask = m->mask;
        u16 size = m->size;
        r = func_020df19c(func_02047ff8, 0, buf, size, mask, flag ? 0xc : 4, flag);
    }
    if (r != 2) {
        func_02043748(p->sub, buf);
        LatchHostError(p, r);
        {
            u32 en = func_020d83fc();
            p->f31b8--;
            func_020d8410(en);
        }
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
