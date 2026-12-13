// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02017ec8 { u32 v; };

struct Pos_02017ec8 { s32 x; s32 y; };

struct Sprite_02017ec8 {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void SetFlag(s32 a);
    void SetPos(s32 x, s32 y) { f10 = x; f14 = y; }
    u8 pad4[0xc];
    s32 f10;
    s32 f14;
    u8 pad18[0xc];
    s32 f24;
};

struct State_02017ec8 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    void *f4;
    u32 f8;
    u32 fc;
    Sprite_02017ec8 *f10;
};

struct Info_02017ec8 { u8 language; u8 pad[0x53]; };

extern "C" {
extern State_02017ec8 data_021149f8;
extern u8 data_02114a24[];
extern u8 data_02114ce4[];
extern void *data_02118ba8;
extern char data_02104698[];
extern char data_021046a8[];
extern const char *data_0210456c[];
extern Sprite_02017ec8 *data_02114a0c[];
extern char data_021046c0[];
extern char data_021046d4[];
extern const Pos_02017ec8 data_0210458c[];
extern u8 *data_027e0188;
extern void *data_021151c4;

void func_02017ea4(void);
void func_020d6b04(void *a, void (*cb)(void), s32 c, void *d, s32 e, s32 f);
void func_020d6da8(void *a);
void func_020d6ddc(void);
void func_0205efe0(void *p);
void func_0203ebb4(void);
u32 func_0203b000(Hash_02017ec8 *h, const char *s);
void *func_0203ef94(const char *s, Hash_02017ec8 h, s32 n);
void func_0203d52c(void *p, s32 n);
void func_020d8578(Info_02017ec8 *info);
Sprite_02017ec8 *func_0203ec04(const char *s, Hash_02017ec8 h, s32 n);
void func_0203d2dc(Sprite_02017ec8 *p, s32 n);
Sprite_02017ec8 *func_0203ed9c(const char *s, Hash_02017ec8 h, s32 n);
void func_020d8488(void);
void func_0203c2a8(void *p, s32 a, s32 b, s32 c);
void func_02017ec8(void);
}

#pragma thumb on

static inline BOOL IsMode2_02017ec8(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline u32 GetPlane_02017ec8(void) {
    return (*(vu32 *)0x04000000 & 0x1f00) >> 8;
}

static inline void SetPlane_02017ec8(u32 p) {
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | (p << 8);
}

static inline u32 GetPlaneSub_02017ec8(void) {
    return (*(vu32 *)0x04001000 & 0x1f00) >> 8;
}

static inline void SetPlaneSub_02017ec8(u32 p) {
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | (p << 8);
}

static inline void SetPos_02017ec8(Sprite_02017ec8 *s, s32 x, s32 y) {
    s->f10 = x;
    s->f14 = y;
}

extern "C" void func_02017ec8(void) {
    Info_02017ec8 info;
    Hash_02017ec8 h1;
    Hash_02017ec8 h2;
    int i;
    const char *name;

    if (data_021149f8.f1 != 0) {
        return;
    }
    func_020d6b04(data_02114a24, func_02017ea4, 0, data_02114ce4, 0x200, 0x10);
    i = 0;
    func_020d6da8(data_02114a24);
    func_020d6ddc();
    func_0205efe0(data_02118ba8);
    SetPlane_02017ec8(GetPlane_02017ec8() & ~0x10);
    SetPlaneSub_02017ec8(GetPlaneSub_02017ec8() & ~0x8);
    func_0203ebb4();
    h1.v = func_0203b000(&h1, data_02104698);
    data_021149f8.f4 = func_0203ef94(data_021046a8, h1, 2);
    func_0203d52c(data_021149f8.f4, 3);
    func_020d8578(&info);
    name = data_0210456c[info.language];
    data_021149f8.f10 = 0;
    h2.v = func_0203b000(&h2, name);
    data_021149f8.f10 = func_0203ec04(name, h2, 1);
    func_0203d2dc(data_021149f8.f10, 0);
    data_021149f8.f10->SetFlag(0);
    SetPos_02017ec8(data_021149f8.f10, 0x80000, 0x60000);
    data_021149f8.f10->f24 = 1;
    data_021149f8.f10->Update();
    {
        Sprite_02017ec8 **arr = data_02114a0c;
        for (; i < 6; i++) {
            Hash_02017ec8 h3;
            h3.v = func_0203b000(&h3, data_021046c0);
            arr[i] = func_0203ed9c(data_021046d4, h3, 1);
            func_0203d2dc(arr[i], 0);
            arr[i]->SetFlag(0);
            { s32 y = *(volatile s32 *)&data_0210458c[i].y; arr[i]->SetPos(data_0210458c[(u32)i].x, y); }
            arr[i]->f24 = 0;
            arr[i]->Update();
        }
    }
    func_020d8488();
    if (data_027e0188 != NULL) {
        data_027e0188[0x2017] = 0;
    }
    if (data_021151c4 != NULL) {
        func_0203c2a8(data_021151c4, 0x7fff, 0, 0x1000);
    }
    data_021149f8.fc = *(vu32 *)0x02fffc3c;
    data_021149f8.f0 = IsMode2_02017ec8() ? TRUE : FALSE;
    data_021149f8.f1 = 1;
}

#pragma thumb reset
