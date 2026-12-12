#include <nitro/types.h>
#include <w55/wlerr.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 code;
    u16 type;
} UnkMsg_02046b08;

void func_02046bf8(void);
void func_02043498(UnkStruct_wlchild *p, UnkMsg_02046b08 *m);
void func_0204055c(u32 a);
void func_0204206c(u32 h, u8 aid);
void func_02041fb8(u32 h, u8 aid);
void func_020de654(s32 a, void (*cb)(void), s32 b);
void func_02042434(u32 h, UnkStruct_wlchild *p);

void func_02046b08(UnkMsg_02046b08 *m) {
    UnkStruct_wlchild *p = data_02117844;
    LatchError(p, m->code);
    switch (m->type) {
    case 0xa:
        func_02043498(p, m);
        if (p->f3190) {
            func_0204055c(p->f3190);
        }
        func_0204206c(p->h, p->f3f04);
        func_02041fb8(p->h, 0);
        func_020de654(0xc, func_02046bf8, 0);
        func_020de654(4, func_02046bf8, 0);
        if (p->f3f08 == 0) {
            func_02042434(p->h, p);
        }
        p->f10 = 4;
        break;
    case 0xb:
    case 0xc:
    case 0xd:
        break;
    }
}

#pragma thumb reset
