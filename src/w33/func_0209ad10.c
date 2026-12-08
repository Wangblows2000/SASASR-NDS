#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

W33Conn *func_0209a7f8(u8 aid);
void *func_020758c0(s32 heap, u32 size);
void func_020758ec(s32 heap, void *p, u32 size);
void func_02075758(s32 kind, s32 code);
void func_020d5208(const void *src, void *dst, u32 size);
void func_02094030(u8 aid, u16 type, void *buf);

void func_0209ad10(u8 aid, const void *buf, s32 size) {
    W33Conn *c = func_0209a7f8(aid);
    void *p;
    c->unk1D = c->unk1E;
    switch (c->type) {
    case 2:
    case 3:
    case 4:
        p = func_020758c0(4, size);
        if (p == NULL) {
            func_02075758(9, -0x17ae9);
            return;
        }
        func_020d5208(buf, p, size);
        func_02094030(aid, c->type, p);
        func_020758ec(4, p, 0);
        break;
    }
}

#pragma thumb reset
