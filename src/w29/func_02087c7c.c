#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nick[11];
    u16 nickLen;
    u16 comment[27];
    u16 commentLen;
} UnkOwnerInfo;

extern u8 data_0212034c;
void func_02087cec(void);
void func_0207cae0(s32 a);
void func_0207c818(s32 a);
void func_020d8578(UnkOwnerInfo *info);
void func_020d5040(u16 v, void *dst, u32 size);
void func_020d5058(const void *src, void *dst, u32 size);
void func_0207c8ac(u16 *name, s32 n);
void func_0207c1b4(s32 a);
void func_02089994(u32 fn);
void func_02089254(s32 a);
void func_0207f11c(u32 fn);
void func_02087f2c(void);
void func_02087d5c(void);

void func_02087c7c(void) {
    UnkOwnerInfo info;
    u16 name[11];
    data_0212034c = 0;
    func_02087cec();
    func_0207cae0(8);
    func_0207c818(2);
    func_020d8578(&info);
    func_020d5040(0, name, sizeof(name));
    func_020d5058(info.nick, name, info.nickLen * 2);
    func_0207c8ac(name, 0x28);
    func_0207c1b4(0);
    func_02089994((u32)func_02087f2c);
    func_02089254(0xb);
    func_0207f11c((u32)func_02087d5c);
}

#pragma thumb reset
