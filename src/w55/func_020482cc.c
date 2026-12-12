#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 code;
    u16 type;
} UnkMsg_020482cc;

void func_02048398(void);
void func_02043498(UnkStruct_wlhost *p, UnkMsg_020482cc *m);
void func_0204054c(u32 a);
u32 func_020de59c(void);
void func_0204206c(u32 h, u8 aid);
void func_020de654(s32 a, void (*cb)(void), s32 b);
void func_02042434(u32 h, UnkStruct_wlhost *p);

void func_020482cc(UnkMsg_020482cc *m) {
    UnkStruct_wlhost *p = data_02117848;
    LatchHostError(p, m->code);
    switch (m->type) {
    case 0xa:
        func_02043498(p, m);
        if (p->f3190) {
            func_0204054c(p->f3190);
        }
        func_0204206c(p->h, func_020de59c());
        func_020de654(0xc, func_02048398, 0);
        func_020de654(4, func_02048398, 0);
        if (p->f31b8 == 0) {
            func_02042434(p->h, p);
        }
        break;
    case 0xb:
    case 0xc:
    case 0xd:
        break;
    }
}

#pragma thumb reset
