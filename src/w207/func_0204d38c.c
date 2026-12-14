#include <nitro/types.h>

typedef struct UnkReq_0204d38c_s {
    u8 pad0[0xc];
    u32 *args;
    s32 mode;
    u8 ret[8];
} UnkReq_0204d38c;

extern void *data_02114d7c;
extern u8 *data_027e0064;
void *func_0202072c(void *);
s32 func_0201faac(void *, u32);
s32 func_0201fa48(void *, u32);
s32 func_0201fad4(void *, u32);
s32 func_0201fa5c(void *, u32);
s32 func_0201fa84(void *, u32);
s32 func_0201fa70(void *, u32);
s32 func_0201fa98(void *, u32);
s32 func_0201fa44(void *);
s32 func_02020778(void *, u32);
s32 func_02020734(void *, u32);
s32 func_02020790(void *, u32);
s32 func_020207b0(void *, u32);
s32 func_02020724(void *);
s32 func_0202071c(void *);
u32 func_02020810(void *);
s32 func_02020818(void *);
s32 func_02020820(void *);
void func_0206c6a0(void *, s32);
void func_0206c650(void *, s32);
void func_0206c68c(void *, s32);

#pragma thumb on
void func_0204d38c(void *self, UnkReq_0204d38c *req) {
    switch (req->args[0]) {
    case 0x8e5d4281:
        if (req->mode == 1) {
            func_0206c6a0(req->ret, func_0201faac(func_0202072c(data_02114d7c), 0));
        } else {
            func_0206c6a0(req->ret, func_0201faac(func_0202072c(data_02114d7c), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x8aa90522:
        if (req->mode == 1) {
            func_0206c650(req->ret, func_0201fa48(func_0202072c(data_02114d7c), 0));
        } else {
            func_0206c650(req->ret, func_0201fa48(func_0202072c(data_02114d7c), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xc49ee20a:
        if (req->mode == 1) {
            func_0206c68c(req->ret, func_0201fad4(func_0202072c(data_02114d7c), 0));
        } else {
            func_0206c68c(req->ret, func_0201fad4(func_0202072c(data_02114d7c), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x93c8d9dc:
        if (req->mode == 1) {
            func_0206c68c(req->ret, func_0201fa5c(func_0202072c(data_02114d7c), 0));
        } else {
            func_0206c68c(req->ret, func_0201fa5c(func_0202072c(data_02114d7c), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x26ed1e6a:
        if (req->mode == 1) {
            func_0206c68c(req->ret, func_02020778(data_02114d7c, 0));
        } else {
            func_0206c68c(req->ret, func_02020778(data_02114d7c, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x323e5b64:
        if (req->mode == 1) {
            func_0206c650(req->ret, func_02020734(data_02114d7c, 0));
        } else {
            func_0206c650(req->ret, func_02020734(data_02114d7c, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0x561ffa61:
        if (req->mode == 1) {
            func_0206c68c(req->ret, func_02020790(data_02114d7c, 0));
        } else {
            func_0206c68c(req->ret, func_02020790(data_02114d7c, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xcf0756f6:
        if (req->mode == 1) {
            func_0206c68c(req->ret, func_0201fa84(func_0202072c(data_02114d7c), 0));
        } else {
            func_0206c68c(req->ret, func_0201fa84(func_0202072c(data_02114d7c), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xb71a94a8:
        if (req->mode == 1) {
            func_0206c68c(req->ret, func_020207b0(data_02114d7c, 0));
        } else {
            func_0206c68c(req->ret, func_020207b0(data_02114d7c, (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xdd31df67:
        func_0206c68c(req->ret, func_0201fa44(func_0202072c(data_02114d7c)));
        break;
    case 0x9c07b10a:
        func_0206c68c(req->ret, func_02020724(data_02114d7c));
        break;
    case 0xf00266cb:
        func_0206c68c(req->ret, func_0202071c(data_02114d7c));
        break;
    case 0xaf27f4e7:
        func_0206c650(req->ret, *(s32 *)((u8 *)data_02114d7c + 0x334));
        break;
    case 0x90c07478:
        if (req->mode == 1) {
            func_0206c68c(req->ret, func_0201fa70(func_0202072c(data_02114d7c), 0));
        } else {
            func_0206c68c(req->ret, func_0201fa70(func_0202072c(data_02114d7c), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xef486420:
        func_0206c68c(req->ret, func_02020810(data_02114d7c) / 10);
        break;
    case 0x624e164f:
        func_0206c68c(req->ret, func_02020818(data_02114d7c));
        break;
    case 0x65a37152:
        func_0206c68c(req->ret, func_02020820(data_02114d7c));
        break;
    case 0xd90810f4:
        func_0206c68c(req->ret, *(s32 *)((u8 *)data_02114d7c + 0x338));
        break;
    case 0x5016dac6:
        if (req->mode == 1) {
            func_0206c650(req->ret, func_0201fa98(func_0202072c(data_02114d7c), 0));
        } else {
            func_0206c650(req->ret, func_0201fa98(func_0202072c(data_02114d7c), (*(u32 **)((u8 *)req + 0xc))[1]));
        }
        break;
    case 0xda79e95a:
        func_0206c650(req->ret, data_027e0064[0xbd1]);
        break;
    }
}
#pragma thumb reset
