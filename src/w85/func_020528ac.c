#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[8];
    u8 *types;
    u32 *vals;
} UnkReq_020528ac;

typedef struct {
    u8 d[0x18];
} UnkEnt_020528ac;

extern u8 *data_027e0064;
extern s32 data_02114d90;
void func_02016044(u8 *g);
void func_02016268(u8 *g);
void func_020161d4(u8 *g);
void func_02016180(u8 *g);
void func_02016228(u8 *g);
void func_020162bc(u8 *g);
void func_020162f8(u8 *g);
void func_02016320(u8 *g);
void func_02015968(UnkEnt_020528ac *e, u32 v);
void func_020158a8(UnkEnt_020528ac *e, u32 v);

static inline UnkEnt_020528ac *Ent_020528ac(void) {
    return (UnkEnt_020528ac *)(data_027e0064 + 0x10) + data_027e0064[0x1484];
}

static inline void Give_020528ac(u32 v) {
    func_02015968(Ent_020528ac(), v);
    func_020158a8(Ent_020528ac(), v);
}

void func_020528ac(void *unused, UnkReq_020528ac *req) {
    switch (req->vals[0]) {
    case 0:
        func_02016044(data_027e0064);
        break;
    case 1:
        func_02016268(data_027e0064);
        break;
    case 2:
        func_020161d4(data_027e0064);
        break;
    case 3:
        func_02016180(data_027e0064);
        break;
    case 4:
        func_02016228(data_027e0064);
        break;
    case 5:
        func_020162bc(data_027e0064);
        break;
    case 6:
        func_020162f8(data_027e0064);
        break;
    case 7:
        func_02016320(data_027e0064);
        break;
    case 8:
        data_02114d90 = 0x12;
        break;
    case 9:
        Give_020528ac(0x3a980);
        break;
    case 10:
        Give_020528ac(0x77a10);
        break;
    case 11:
        Give_020528ac(0xf1b30);
        break;
    case 12:
        Give_020528ac(0x1e5d70);
        break;
    case 13:
        Give_020528ac(0x3ce1f0);
        break;
    case 14:
        Give_020528ac(0x79eaf0);
        break;
    }
}

#pragma thumb reset
