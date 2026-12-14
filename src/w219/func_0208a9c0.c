#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[6];
} UnkMac_0208a9c0;

typedef struct {
    u8 info[0x16];
    UnkMac_0208a9c0 mac;  /* 0x16 */
    u16 aid;              /* 0x1c */
} UnkEnt_0208a9c0;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    UnkEnt_0208a9c0 ent[15];  /* 0x0e */
    u8 pad[0x1b140 - 0xe - 15 * 0x1e];
    u32 f1b140;
    u32 f1b144;
} UnkStruct_0212037c;

typedef struct {
    u16 f0;
    u8 pad2[8];
    UnkMac_0208a9c0 mac;  /* 0x0a */
} UnkArg_0208a9c0;

extern UnkStruct_0212037c *data_0212037c;

u32 func_020d83fc(void);
void func_020d8410(u32 e);
s32 func_0208abc0(void);
s32 func_0208ac04(u16 aid);
void func_0208a9a0(void);
void func_0208a72c(u16 aid);
void func_0208a6cc(u16 aid);
void *func_020d12ac(u16 aid);
void func_020d5208(const void *src, void *dst, u32 n);
void func_0208a7b4(u16 aid);
void func_0208abb4(s32 a);
void func_020d86f4(void);

void func_0208a9c0(u16 aid, s32 ev, UnkArg_0208a9c0 *arg) {
    switch (ev) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
        break;
    case 2:
        if (func_0208abc0() == 2) {
            UnkStruct_0212037c *p = data_0212037c;
            u32 e = func_020d83fc();
            p->f2 |= (u16)(1 << aid);
            func_020d8410(e);
            {
                u8 *d = data_0212037c->ent[aid - 1].mac.b;
                d[0] = arg->mac.b[0];
                d[1] = arg->mac.b[1];
                d[2] = arg->mac.b[2];
                d[3] = arg->mac.b[3];
                d[4] = arg->mac.b[4];
                d[5] = arg->mac.b[5];
            }
            data_0212037c->ent[aid - 1].aid = aid;
        }
        break;
    case 3:
        if (func_0208ac04(aid) != 6) {
            u16 mask = ~(1 << aid);
            u32 e = func_020d83fc();
            data_0212037c->f2 &= mask;
            data_0212037c->f4 &= mask;
            data_0212037c->f6 &= mask;
            data_0212037c->f8 &= mask;
            data_0212037c->fa &= mask;
            data_0212037c->fc &= mask;
            func_020d8410(e);
            func_0208a9a0();
        }
        break;
    case 10:
        if (func_0208abc0() != 2) {
            func_0208a72c(aid);
        } else {
            void *src;
            data_0212037c->f4 |= (u16)(1 << aid);
            func_0208a6cc(aid);
            src = func_020d12ac(aid);
            if (src) {
                func_020d5208(src, data_0212037c->ent[aid - 1].info, 0x16);
            }
        }
        break;
    case 14:
        data_0212037c->f4 &= (u16)~(1 << aid);
        data_0212037c->f6 |= (u16)(1 << aid);
        if (func_0208abc0() == 3) {
            func_0208a7b4(aid);
        }
        break;
    case 7:
        data_0212037c->f8 &= (u16)~(1 << aid);
        data_0212037c->fa |= (u16)(1 << aid);
        break;
    case 9:
        data_0212037c->fa &= (u16)~(1 << aid);
        data_0212037c->fc |= (u16)(1 << aid);
        func_0208a9a0();
        break;
    case 12:
        if (func_0208abc0() == 4) {
            func_0208abb4(5);
        } else {
            func_0208abb4(0);
        }
        if (data_0212037c->f1b144) {
            data_0212037c->f1b144 = 0;
        }
        if (data_0212037c->f1b140) {
            data_0212037c->f1b140 = 0;
        }
        break;
    case 13:
        switch (arg->f0) {
        case 8:
            break;
        case 1:
        case 2:
        case 9:
            func_0208abb4(7);
            break;
        }
        break;
    default:
        func_020d86f4();
        break;
    }
}

#pragma thumb reset
