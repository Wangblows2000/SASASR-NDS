#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_0200e2c0_Sub {
    u8 unk0[0x44];
    u32 unk44;
    u8 unk48[0x30];
    void *unk78;
} UnkStruct_0200e2c0_Sub;

typedef struct UnkStruct_0200e2c0 {
    u8 unk0[0x40];
    UnkStruct_0200e2c0_Sub *unk40;
    u8 unk44[0xc];
    u32 unk50;
    u8 unk54[4];
    u8 unk58;
} UnkStruct_0200e2c0;

typedef struct UnkStruct_0200e2c0_Glob {
    void *unk0;
    u32 unk4;
    void *unk8;
} UnkStruct_0200e2c0_Glob;

extern char data_02103d8c[];
extern char data_02103d94[];
extern char data_02103da0[];
extern u32 data_027e006c;
extern u32 data_027e0188;
extern UnkStruct_0200e2c0_Glob data_02114610;
extern u8 data_02114614[];

void func_0200ef1c(UnkStruct_0200e2c0 *s);
u32 func_0203b000(UnkStruct_Handle4 *h, const char *str);
void func_0200efb4(UnkStruct_0200e2c0 *s, UnkStruct_Handle4 h, const char *str, s32 c);
void func_02030d84(u32 a, UnkStruct_0200e2c0 *s);
void *func_02004fac(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c);
void func_02039b7c(u32 a, void *p, u32 b);

static inline UnkStruct_Handle4 Hash_0200e2c0(const char *str) {
    UnkStruct_Handle4 h;
    h.v = func_0203b000(&h, str);
    return h;
}

static inline UnkStruct_Handle4 Make_0200e2c0(u32 v) {
    UnkStruct_Handle4 h;
    h.v = v;
    return h;
}

BOOL func_0200e2c0(UnkStruct_0200e2c0 *s) {
    s->unk50 = 0;
    func_0200ef1c(s);
    func_0200efb4(s, Hash_0200e2c0(data_02103d8c), data_02103d94, 1);
    func_02030d84(data_027e006c, s);
    if (data_02114610.unk0 == NULL) {
        void *p = func_02004fac(Hash_0200e2c0(data_02103d8c), Hash_0200e2c0(data_02103da0), Make_0200e2c0(-1));
        data_02114610.unk0 = p;
        data_02114610.unk4 = 0;
        data_02114610.unk8 = p;
        s->unk40->unk78 = data_02114614;
        s->unk58 = 1;
    } else {
        s->unk58 = 0;
    }
    func_02039b7c(data_027e0188, s->unk40, 1);
    s->unk40->unk44 = 0x133;
    return TRUE;
}

#pragma thumb reset
