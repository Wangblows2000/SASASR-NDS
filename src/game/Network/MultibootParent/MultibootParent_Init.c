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

extern u16 sMultibootTitle[];
extern u16 sMultibootIntroduction[];

void OS_GetOwnerInfo(Owner_020407e8 *o);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u32 NetHeap_Alloc(void *heap, u32 size, u16 tag);
s32 MB_Init(u32 a, User_020407e8 *u, u32 b, u16 c, u32 d);
void OS_Terminate(void);
BOOL MB_SetParentCommParam(u16 a, u16 b);
void MB_CommSetParentStateCallback(void (*cb)(void));
void MultibootParent_ParentStateCallback(void);

void MultibootParent_Init(Obj_020407e8 *o, u32 a1, u16 a2, const u16 *s1, const u16 *s2, const u16 *nick, u32 nickLen)
{
    Owner_020407e8 owner;
    User_020407e8 user;
    s32 i;

    o->f38 = a2;
    for (i = 0; i < 0x30; i++) {
        if ((sMultibootTitle[i] = s1[i]) == 0) {
            break;
        }
    }
    sMultibootTitle[0x30] = 0;
    for (i = 0; i < 0x60; i++) {
        if ((sMultibootIntroduction[i] = s2[i]) == 0) {
            break;
        }
    }
    sMultibootIntroduction[0x60] = 0;
    OS_GetOwnerInfo(&owner);
    user.favoriteColor = owner.favoriteColor;
    if (nick != NULL && nickLen != 0) {
        user.nameLength = nickLen;
        MI_CpuCopy8(nick, user.name, nickLen * 2);
    } else {
        user.nameLength = owner.nickNameLength;
        MI_CpuCopy8(owner.nickName, user.name, owner.nickNameLength * 2);
    }
    user.playerNo = 0;
    o->f2c = NetHeap_Alloc(o->heap, 0xb100, 0x3d);
    if (MB_Init(o->f2c, &user, a1, a2, 2) != 0) {
        OS_Terminate();
    }
    MB_SetParentCommParam(0x100, 1);
    MB_CommSetParentStateCallback(MultibootParent_ParentStateCallback);
    o->f0 = 1;
}

#pragma thumb reset
