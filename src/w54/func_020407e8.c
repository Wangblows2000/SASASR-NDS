#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 birthday[2];
    u16 nickName[11];
    u16 nickNameLength;
    u16 comment[27];
    u16 commentLength;
} Owner_020407e8;

typedef struct {
    u8 favoriteColor : 4;
    u8 playerNo : 4;
    u8 nameLength;
    u16 name[10];
} User_020407e8;

typedef struct {
    u16 f0;
    u8 pad2[0x2a];
    u32 f2c;
    u32 f30;
    void *heap;
    u16 f38;
} Obj_020407e8;

extern u16 data_02117640[];
extern u16 data_021176a4[];

void func_020d8578(Owner_020407e8 *o);
void func_020d5208(const void *src, void *dst, u32 n);
u32 func_02043668(void *heap, u32 size, u16 tag);
s32 func_020d3db8(u32 a, User_020407e8 *u, u32 b, u16 c, u32 d);
void func_020d86f4(void);
BOOL func_020d3f58(u16 a, u16 b);
void func_020d128c(void (*cb)(void));
void func_020408cc(void);

void func_020407e8(Obj_020407e8 *o, u32 a1, u16 a2, const u16 *s1, const u16 *s2, const u16 *nick, u32 nickLen)
{
    Owner_020407e8 owner;
    User_020407e8 user;
    s32 i;

    o->f38 = a2;
    for (i = 0; i < 0x30; i++) {
        if ((data_02117640[i] = s1[i]) == 0) {
            break;
        }
    }
    data_02117640[0x30] = 0;
    for (i = 0; i < 0x60; i++) {
        if ((data_021176a4[i] = s2[i]) == 0) {
            break;
        }
    }
    data_021176a4[0x60] = 0;
    func_020d8578(&owner);
    user.favoriteColor = owner.favoriteColor;
    if (nick != NULL && nickLen != 0) {
        user.nameLength = nickLen;
        func_020d5208(nick, user.name, nickLen * 2);
    } else {
        user.nameLength = owner.nickNameLength;
        func_020d5208(owner.nickName, user.name, owner.nickNameLength * 2);
    }
    user.playerNo = 0;
    o->f2c = func_02043668(o->heap, 0xb100, 0x3d);
    if (func_020d3db8(o->f2c, &user, a1, a2, 2) != 0) {
        func_020d86f4();
    }
    func_020d3f58(0x100, 1);
    func_020d128c(func_020408cc);
    o->f0 = 1;
}

#pragma thumb reset
