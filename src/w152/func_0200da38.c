// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkSnd_0200da38 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void Play(u16 id);
    virtual void v25();
    virtual void SetVol(s32 v);
};

struct UnkSpr_0200da38 {
    u8 pad0[0x10];
    fx32 f10;
    fx32 f14;
    u8 pad18[0x30 - 0x18];
    s32 f30;
};

struct UnkHud_0200da38 {
    u8 pad0[4];
    u32 f4;
    s32 f8[5];
    s32 f1c;
    u8 pad20[0x54 - 0x20];
    UnkSpr_0200da38 *f54[8];
    UnkSpr_0200da38 *f74[5][8];
};

struct UnkRacer_0200da38 {
    u8 pad0[0xaa8];
    u32 faa8;
    u8 padaac[0xacc - 0xaac];
    u8 facc;
};

typedef struct {
    u8 pad0[0x3c];
    s32 f3c;
    u8 pad40[0x120 - 0x40];
    s32 f120[5];
} UnkSub_0200da38;

struct UnkG64_0200da38 {
    u8 pad0[0xacc];
    UnkSub_0200da38 sub;
};

struct UnkG6c_0200da38 {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x774 - 0x50];
    s32 f774;
    s32 f778;
};

struct UnkStruct_0200da38 {
    u8 pad0[0x10];
    UnkHud_0200da38 *f10;
    u8 pad14[0x9c - 0x14];
    s32 f9c;
    u8 pada0[0xa8 - 0xa0];
    s32 fa8;
    s32 fac;
};

extern "C" {

extern UnkG64_0200da38 *data_027e0064;
extern UnkG6c_0200da38 *data_027e006c;
extern UnkRacer_0200da38 *data_027e0074[];
extern void *data_02118ba8;
extern void *data_02114d7c;
extern u8 data_02118c0c[];
extern u32 data_02103af8[];
extern u8 data_02103aec[];
extern void *data_027e0188;

void func_0204007c(s32 a);
void func_020412e8(s32 a);
void func_02007960(void *a, s32 b);
void func_0205f070(void *a);
UnkSnd_0200da38 *func_0205e478(void);
s32 func_02031e64(void *a);
void func_02028f58(s32 a, s32 b);
s32 func_0202072c(void *a);
s32 func_0201fac0(s32 a, s32 b);
void func_02064ba8(void *a, u32 b, s32 c);
void func_02064e78(void *a, u32 b, u32 c, s32 d);
void func_02064c74(void *a, u32 b, u32 c);
void func_02064ac0(void *a, u32 b, u32 c, u32 d, s32 e, s32 f);
void func_0200d814(UnkHud_0200da38 *h, s32 v, UnkSpr_0200da38 **row);
void func_0200d674(UnkHud_0200da38 *h);
void func_02039b7c(void *a, void *b, s32 c);
void func_0200da38(UnkStruct_0200da38 *self, u32 mode);

}

#pragma thumb on

static inline void SetPos_0200da38(UnkSpr_0200da38 *e, fx32 x, fx32 y)
{
    e->f10 = x;
    e->f14 = y;
}

static inline BOOL IsDL_0200da38(void)
{
    return *(u16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_0200da38(UnkStruct_0200da38 *self, u32 mode)
{
    BOOL dl;
    s32 rank;
    u32 v;
    s32 n;
    s32 i;
    s32 t;
    u32 j;
    UnkHud_0200da38 *h;

    dl = TRUE;
    self->fa8 = 1;
    self->fac = 0;
    func_0204007c(1);
    if (*(u16 *)0x02fffc40 != 2) {
        dl = FALSE;
    }
    if (dl) {
        func_020412e8(0);
    }
    func_02007960(data_027e006c->f4c, 0);
    i = 0;
    t = data_027e0064->sub.f3c;
//V1
    if (t == 0xd || t == 0xe || (u32)t == 0xc) {
//EV1
        rank = mode;
        if (!IsDL_0200da38()) {
            s32 r;
            func_0205f070(data_02118ba8);
            func_0205e478()->Play(mode == 1 ? 0x1c : 0x1d);
            func_0205e478()->SetVol(0x46);
            if ((r = func_02031e64(data_027e006c)) != 0) {
                func_02028f58(r, mode == 1 ? 1 : 0);
            }
        }
    } else {
        v = data_027e0074[func_0201fac0(func_0202072c(data_02114d7c), i)]->faa8;
        n = data_027e006c->f774;
        rank = n;
        for (; i < n; i++) {
            if (data_027e0074[i]->faa8 >= v) {
                rank--;
            } else if (data_027e0074[i]->facc == 0) {
                rank--;
            }
        }
        rank++;
        if (!IsDL_0200da38()) {
            s32 r;
            func_0205f070(data_02118ba8);
            mode &= ~3;
            func_0205e478()->Play(mode ? 0x1d : 0x1c);
            func_0205e478()->SetVol(0x46);
            if ((r = func_02031e64(data_027e006c)) != 0) {
                func_02028f58(r, mode == 0 ? 1 : 0);
            }
        }
    }
    if (rank > 6) {
        rank = 6;
    } else if (rank < 1) {
        rank = 1;
    }
    if (data_027e006c->f778 == 1) {
        func_02064ba8(data_02118c0c, 0x8d273a4a, 1);
    } else {
        func_02064e78(data_02118c0c, 0x8d273a4a, data_02103af8[(u32)(rank - 1)], 1);
        func_02064c74(data_02118c0c, 0x8d273a4a, data_02103af8[(u32)(rank - 1)]);
    }
    func_02064ac0(data_02118c0c, 0x91081d04, 0x60b1fef3, 0x797fa9cc, 0, 1);
    self->f9c = 1;
    h = self->f10;
    if (h != 0) {
        h->f1c = 0;
        for (j = 0; j < h->f4; j++) {
            UnkSub_0200da38 *sub = &data_027e0064->sub;
            s32 v = j >= 5 ? 0 : sub->f120[j];
            fx32 x;
            s32 k;
            h->f8[j] = v;
            h->f1c += v;
            func_0200d814(h, h->f8[j], h->f74[j]);
            x = h->f74[j][0]->f10;
            for (k = 0; k < 8; k++) {
                SetPos_0200da38(h->f74[j][k], x, h->f74[j][k]->f14);
                x += data_02103aec[h->f74[j][k]->f30] << 12;
            }
        }
        func_0200d814(h, h->f1c, h->f54);
        {
            fx32 x = h->f54[0]->f10;
            for (i = 0; i < 8; i++) {
                SetPos_0200da38(h->f54[i], x, h->f54[i]->f14);
                x += data_02103aec[h->f54[i]->f30] << 12;
            }
        }
        func_0200d674(self->f10);
    }
    func_02039b7c(data_027e0188, self, 3);
}

#pragma thumb reset
