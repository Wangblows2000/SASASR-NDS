#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

typedef struct {
    void *vt;
    u32 f4;
    void *f8;
    UnkObjList_02020ee8 list;
    u8 pad[0x208 - 0xc - sizeof(UnkObjList_02020ee8)];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
} UnkStruct_020211dc;

extern void *data_027e006c;
extern u8 *data_027e0064;
extern void *data_021151ec;
extern u8 data_02114d80[];
extern char data_02105cec[];
extern char data_02105cf8[];
extern char data_02105d00[];
extern char data_02105d0c[];

void *func_02031e64(void *);
void func_0203c914(void *, void *, const char *, const char *, s32, s32);
void func_0202976c(void *, u32);
void func_0205df18(const char *);
void func_02056ff4(char *, s32, const char *, ...);
void func_02020ee8(UnkObjList_02020ee8 *);
void func_020215d0(UnkStruct_020211dc *, s32);

void func_020211dc(UnkStruct_020211dc *p) {
    u8 *o;
    p->f8 = func_02031e64(data_027e006c);
    p->f211 = 1;
    p->f210 = 0;
    p->f20c = 0;
    p->f208 = 0;
    func_0203c914(data_021151ec, data_02114d80, data_02105cec, data_02105cf8, 1, 0);
    p->f4 = *(u32 *)(data_027e0064 + 0xb20);
    if (data_027e0064[0xbd4] != 0) {
        func_0202976c(p->f8, *(u32 *)(data_027e0064 + 0xb94));
    }
    func_0205df18(data_02105d00);
    o = data_027e0064 + 0xacc;
    if (o != NULL) {
        char buf[32];
        func_02056ff4(buf, 0x1f, data_02105d0c, *(u32 *)(o + 0xb8));
        func_0205df18(buf);
    }
    func_02020ee8(&p->list);
    func_020215d0(p, 0);
}

#pragma thumb reset
