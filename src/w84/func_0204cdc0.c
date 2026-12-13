#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u32 *args;
    s32 nargs;
    u8 ret[8];
} UnkReq_0204cdc0;

typedef struct {
    u8 pad0[0xae4];
    u8 fae4;
    u8 padae5[0xb08 - 0xae5];
    s32 fb08;
    s32 fb0c;
    s32 fb10;
    s32 fb14;
    s32 fb18;
    s32 fb1c;
    u8 padb20[0xb44 - 0xb20];
    s32 fb44[5];
    s32 fb58;
    u8 padb5c[0xb8c - 0xb5c];
    s32 fb8c;
    u8 padb90[0xb98 - 0xb90];
    s32 fb98;
    u8 padb9c[0xbd0 - 0xb9c];
    u8 fbd0;
} UnkG_0204cdc0;

extern UnkG_0204cdc0 *data_027e0064;
extern UnkG_0204cdc0 *data_027e0074[];
void func_0206c650(void *, s32);
void func_0206c68c(void *, s32);

#pragma thumb on
void func_0204cdc0(void *self, UnkReq_0204cdc0 *req) {
    switch (req->args[0]) {
    case 0x0b2783c6:
        func_0206c650(req->ret, data_027e0064->fb0c);
        break;
    case 0x84dd774d:
        func_0206c650(req->ret, data_027e0064->fb10);
        break;
    case 0x33c79630:
        func_0206c650(req->ret, data_027e0064->fb08);
        break;
    case 0x51bd047c:
        if (req->nargs == 2) {
            func_0206c650(req->ret, data_027e0064->fb44[req->args[1]]);
        } else {
            func_0206c650(req->ret, data_027e0064->fb44[0]);
        }
        break;
    case 0xf87283ba: {
        UnkG_0204cdc0 *p;
        if (req->nargs == 2) {
            p = data_027e0074[req->args[1]];
        } else {
            p = data_027e0074[0];
        }
        if (p != 0) {
            func_0206c650(req->ret, p->fb58);
        }
        break;
    }
    case 0xe095fdd9:
        func_0206c68c(req->ret, data_027e0064->fae4);
        break;
    case 0x718d6b7b:
        func_0206c650(req->ret, data_027e0064->fb8c);
        break;
    case 0x9318dd41:
        func_0206c650(req->ret, data_027e0064->fb18);
        break;
    case 0x4ecf88cf:
        func_0206c650(req->ret, data_027e0064->fb1c);
        break;
    case 0x28c185dc:
        func_0206c650(req->ret, data_027e0064->fb98);
        break;
    case 0x2ab90129:
        func_0206c650(req->ret, data_027e0064->fbd0);
        break;
    case 0x7c34e3dc:
        func_0206c650(req->ret, data_027e0064->fb14);
        break;
    }
}
#pragma thumb reset
