#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    char fc[0x24];
    char f30[0x24];
    char f54[0x28];
    s32 f7c;
    s32 f80;
    u8 pad84[0x3fc];
    s32 f480;
    s32 f484;
    s32 f488;
    s32 f48c;
    u8 pad490[4];
    s32 f494;
    u8 f498[0x104];
    u8 f59c[0x108];
    s32 f6a4;
    s32 f6a8;
    u8 pad6ac[8];
    s32 f6b4;
    u8 pad6b8[4];
    s32 f6bc;
    u8 pad6c0[0x110];
    u16 f7d0;
    u8 pad7d2[2];
    s32 f7d4;
} UnkStruct_020b387c;

extern s32 __GSIACResult;
extern u8 data_021136a4[];

void SBAllocateServerList(UnkStruct_020b387c *c);
void SBRefStrHash(UnkStruct_020b387c *c);
char *strcpy(char *dst, const char *src);
void SBSetLastListErrorPtr(UnkStruct_020b387c *c, const u8 *s);
u32 current_time(void);
void srand(u32 seed);
void SocketStartUp(void);

void SBServerListInit(UnkStruct_020b387c *c, const char *s1, const char *s2, const char *s3, s32 a4, BOOL force, s32 a6, s32 a7) {
    if (!force && __GSIACResult != 1) {
        return;
    }
    c->f0 = 1;
    SBAllocateServerList(c);
    SBRefStrHash(c);
    strcpy(c->fc, s1);
    strcpy(c->f30, s2);
    strcpy(c->f54, s3);
    c->f488 = a6;
    c->f48c = 0;
    c->f494 = a7;
    c->f6a4 = 0;
    c->f6b4 = -1;
    c->f80 = 0;
    c->f7c = 0;
    c->f8 = 0;
    c->f484 = -1;
    c->f480 = 0;
    c->f6a8 = 0;
    c->f6bc = a4;
    c->f498[0] = data_021136a4[0];
    c->f59c[0] = *(volatile u8 *)data_021136a4; /* the ROM loads it twice */
    SBSetLastListErrorPtr(c, data_021136a4);
    c->f7d4 = 0;
    c->f7d0 = 0x80;
    srand(current_time());
    SocketStartUp();
}

#pragma thumb reset
