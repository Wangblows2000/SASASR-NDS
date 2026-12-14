// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Ui_02030ee4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void Close();
};

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    u8 f10;
    u8 f11;
} Menu_02030ee4;

typedef struct {
    u8 pad0[0x4c];
    void *f4c;
    Menu_02030ee4 *f50;
    u8 pad54[0x60 - 0x54];
    Ui_02030ee4 *f60;
    u8 pad64[0x77c - 0x64];
    s32 f77c;
    s32 f780;
    u8 pad784[0x78c - 0x784];
    u8 f78c;
    u8 f78d;
    u8 f78e;
    u8 f78f;
    s32 f790;
    u8 f794;
    u8 pad795[0x798 - 0x795];
    u32 f798;
    u8 pad79c[0x7a4 - 0x79c];
    u8 f7a4;
} Self_02030ee4;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1c - 0x11];
    s32 f1c;
} Glob_02030ee4;

extern "C" {
extern Glob_02030ee4 *data_021151c4;
extern s32 *data_02114f18;
extern void *data_021151ec;
extern void *data_027e018c;
extern u8 *data_027e0188;
extern u8 *data_027e0060;
s32 func_02018270(void);
void func_02008648(Menu_02030ee4 *m);
BOOL func_02042fb8(void *);
void *func_02043154(void *);
s32 func_02042944(void *);
BOOL func_02042958(void *, s32);
s32 func_020427c0(void *);
s32 func_02042800(void *);
u8 func_02041f94(void *);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020431e4(void *, void *buf, s32 len, s32 a);
void func_0204290c(void *, s32);
void func_020428d0(void *, s32);
void func_02007214(void *);
void func_0200725c(void *);
void func_02007248(void *);
void func_02007270(void *, s32);
void func_0200733c(void *, s32);
s32 func_0203c8f8(void *);
void func_0203c8fc(void *, s32);
void func_02008334(Menu_02030ee4 *m, s32 a, s32 b);
void func_02030ee4(Self_02030ee4 *self);
}

static inline BOOL IsMode2_02030ee4(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

static inline BOOL CheckDone_02030ee4(void)
{
    s32 *p = data_02114f18;
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p[4] == 1) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb on

void func_02030ee4(Self_02030ee4 *self)
{
    BOOL ok;
    BOOL ok2;
    s32 n;
    u32 t;
    u8 buf[8];

    if (!self->f78e) {
    if (self->f78f) {
        self->f60->Close();
        return;
    }
    data_021151c4->f10 = (self->f78c && self->f50->f10 && !self->f50->f11) ? 1 : 0;
    if (IsMode2_02030ee4() || func_02018270()) {
        return;
    }
    if (self->f794) {
        if (self->f78c) {
            if (self->f50->f10) {
                func_02008648(self->f50);
            }
            self->f78c = self->f50->f10;
            if (self->f50->f11 || !self->f50->f10) {
                if (func_02042fb8(data_027e018c)) {
                    self->f78c = 1;
                    if (!self->f50->f11) {
                        if (func_02042944(func_02043154(data_027e018c)) == 0xce) {
                            if (func_02042958(func_02043154(data_027e018c), 0xce)) {
                                n = func_020427c0(func_02043154(data_027e018c)) + func_02042800(func_02043154(data_027e018c));
                                if (n < 10) {
                                    n = 10;
                                }
                                if (n > 0xf0) {
                                    n = 0xf0;
                                }
                                buf[0] = 6;
                                buf[1] = func_02041f94(func_02043154(data_027e018c));
                                self->f798 = n + 0xb4 + *(u32 *)0x02fffc3c;
                                func_020d5208(&self->f798, &buf[2], 4);
                                func_020431e4(data_027e018c, buf, 6, -1);
                                func_0204290c(func_02043154(data_027e018c), 0xcb);
                            }
                        } else if (func_02042944(func_02043154(data_027e018c)) == 0xcb) {
                            t = self->f798;
                            if (t != 0 && *(u32 *)0x02fffc3c >= t) {
                                self->f78c = 0;
                            } else if (t == *(u32 *)0x02fffc3c + 0xb4) {
                                func_02007214(self->f4c);
                            }
                        } else {
                            func_020428d0(func_02043154(data_027e018c), 0xce);
                        }
                    }
                }
            }
            data_027e0188[0x209c] = self->f78c;
            data_027e0060[0x64c] = self->f78c;
            if (!self->f78c) {
                if (self->f77c == 1 && self->f780 != 0) {
                    func_0200725c(self->f4c);
                    func_02007270(self->f4c, 1);
                }
                func_0200733c(self->f4c, 1);
            }
        }
        ok = !self->f78c;
        if (ok) {
            ok = CheckDone_02030ee4();
        }
        if (ok) {
            ok = self->f78d;
            if (ok) {
                ok = TRUE;
                if (data_021151c4->f1c >= 0x333) {
                    ok = FALSE;
                }
            }
        }
        ok2 = FALSE;
        if (!self->f78c && self->f790 >= 0) {
            ok2 = TRUE;
        }
        if (ok) {
            if (self->f50->f10) {
                return;
            }
            if (self->f77c == 1 && self->f780 != 0) {
                func_02007248(self->f4c);
                func_02007270(self->f4c, 0);
            }
            func_0200733c(self->f4c, 0);
            if (func_02042fb8(data_027e018c)) {
                func_020428d0(func_02043154(data_027e018c), 0xcd);
            }
            func_02008334(self->f50, 0, 0);
            data_027e0060[0x64c] = 1;
            data_027e0188[0x209c] = 1;
            self->f78c = 1;
            self->f798 = 0;
            self->f790 = -1;
            return;
        }
        if (ok2 && !self->f50->f10) {
            func_02008334(self->f50, self->f790, 1);
            data_027e0060[0x64c] = 1;
            data_027e0188[0x209c] = 1;
            self->f78c = 1;
            self->f798 = 0;
            self->f790 = -1;
        }
        return;
    }
    if (self->f50->f10) {
        func_02008648(self->f50);
        self->f78c = self->f50->fc != 0;
        return;
    }
    if (self->f50->fc) {
        data_021151c4->f10 = 0;
        self->f78c = 1;
        return;
    }
    if (CheckDone_02030ee4() && self->f78d && data_021151c4->f1c < 0x333) {
        func_0200733c(self->f4c, 0);
        func_02008334(self->f50, 0, 1);
        self->f7a4 = 1;
    }
    }
}

#pragma thumb reset
