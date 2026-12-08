#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 b;
} Path_0200551c;

typedef struct {
    u8 data[0x48];
} File_0200551c;

typedef struct {
    u8 data[0x14];
} Ctx_0200551c;

typedef struct {
    s32 len;
    u8 pad4[8];
    union {
        u8 *buf;
        u8 flag;
    } u;
    Path_0200551c path;
    s32 pos;
} Obj_0200551c;

typedef struct {
    u8 f0;
    u8 f1;
} Cfg_0200551c;

extern Cfg_0200551c data_021145c8;

void func_020d5208(const void *, void *, u32);
void func_020d5bcc(Ctx_0200551c *, void *, const void *);
s32 func_020d5bf0(Ctx_0200551c *, const void *, s32);
void func_020d86f4(void);
void func_020cb280(File_0200551c *);
BOOL func_020cb33c(File_0200551c *, Path_0200551c);
s32 func_020cb45c(File_0200551c *, void *, s32);
void func_020cb3b8(File_0200551c *);

#pragma thumb on

s32 func_0200551c(Obj_0200551c *o, void *dst, s32 n)
{
    File_0200551c f;
    Ctx_0200551c cm;
    Ctx_0200551c cf;
    u8 buf[0x40];
    u32 hm;
    u32 hf;
    s32 k;

    if (n <= 0 || dst == NULL) {
        return -(n != 0);
    }
    if (data_021145c8.f1) {
        if (o->u.buf == NULL) {
            return -1;
        }
        func_020d5208(o->u.buf, &hm, 4);
        o->pos += 4;
        func_020d5bcc(&cm, dst, &hm);
        for (;;) {
            k = 0x40;
            if (o->len - o->pos < 0x40) {
                k = o->len - o->pos;
            }
            if (k <= 0) {
                func_020d86f4();
            }
            if (func_020d5bf0(&cm, o->u.buf + o->pos, k) == 0) {
                o->pos += k;
                break;
            }
            o->pos += k;
        }
        return hm >> 8;
    } else {
        if (o->u.flag == 0) {
            return -1;
        }
        func_020cb280(&f);
        func_020cb33c(&f, o->path);
        func_020cb45c(&f, &hf, 4);
        func_020d5bcc(&cf, dst, &hf);
        do {
            k = func_020cb45c(&f, buf, 0x40);
            if (k <= 0) {
                func_020d86f4();
            }
        } while (func_020d5bf0(&cf, buf, k) != 0);
        func_020cb3b8(&f);
        return hf >> 8;
    }
}

#pragma thumb reset
