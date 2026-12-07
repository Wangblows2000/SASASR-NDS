#include <nitro/types.h>

#pragma thumb on

extern void *data_02118ba8;
extern u8 data_027e006c[];

typedef struct UnkObj_0200c688 {
    void (**vt)();
} UnkObj_0200c688;

void func_0205f070(void *);
UnkObj_0200c688 *func_0205e478(void);
void *func_02031e64(void *);
void func_02028f58(void *, s32);
void func_02007960(void *, s32);

void func_0200c688(s32 *p, s32 a, s32 b) {
    s32 id;
    UnkObj_0200c688 *o;
    *p = a;
    func_0205f070(data_02118ba8);
    id = 0x1c;
    if (b == 0) {
        id = 0x1d;
    }
    o = func_0205e478();
    o->vt[0x60 / 4](o, (u16)id);
    o = func_0205e478();
    o->vt[0x68 / 4](o, 0x46);
    {
        void *r = func_02031e64(*(void **)data_027e006c);
        if (r != NULL) {
            func_02028f58(r, b);
        }
    }
    func_02007960(*(void **)(*(u8 **)data_027e006c + 0x4c), 0);
}

#pragma thumb reset
