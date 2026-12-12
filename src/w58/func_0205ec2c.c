// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205ec2c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void v6(u32 vol);
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12();
    virtual void v13();
};

struct UnkVec_0205ec2c {
    s32 x, y, z;
    UnkVec_0205ec2c() {}
    UnkVec_0205ec2c(s32 a, s32 b, s32 c) : x(a), y(b), z(c) {}
    UnkVec_0205ec2c(const UnkVec_0205ec2c &o) : x(o.x), y(o.y), z(o.z) {}
    UnkVec_0205ec2c &operator=(const UnkVec_0205ec2c &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct UnkCam_0205ec2c {
    u8 pad0[0x28];
    UnkVec_0205ec2c pos;
};

struct UnkWorld_0205ec2c {
    u8 pad0[0x48];
    UnkCam_0205ec2c *cam;
};

#define ABS_0205ec2c(a) ((a) < 0 ? -(a) : (a))
#define MAX_0205ec2c(a, b) ((a) < (b) ? (b) : (a))

extern "C" {

extern u32 data_0210a13c;
extern u32 data_0210a23c;
extern UnkWorld_0205ec2c *data_027e006c;
extern char data_0210a610[];

UnkObj_0205ec2c *func_0205e484(u32 key);
u32 func_02058f98(UnkObj_0205ec2c *o);
u32 func_02058f94(UnkObj_0205ec2c *o);
void func_0205966c(UnkObj_0205ec2c *o, s32 a);
void func_020595ac(UnkObj_0205ec2c *o, void *r);
void func_02028d7c(const char *fmt, ...);

static inline UnkVec_0205ec2c GetPos_0205ec2c(UnkCam_0205ec2c *c) {
    return c->pos;
}

static inline s32 Dist_0205ec2c(const UnkVec_0205ec2c *a, const UnkVec_0205ec2c *b) {
    s32 dx, dy, dz;
    dx = a->x - b->x;
    dx = ABS_0205ec2c(dx);
    dy = a->y - b->y;
    dy = ABS_0205ec2c(dy);
    dz = a->z - b->z;
    dz = ABS_0205ec2c(dz);
    return MAX_0205ec2c(dx, MAX_0205ec2c(dy, dz));
}

void func_0205ec2c(void *a, u32 key, void *c, s32 flag, UnkVec_0205ec2c *pos) {
    UnkObj_0205ec2c *o = func_0205e484(key);
    u16 vol;
    if (o != NULL && (data_0210a13c == func_02058f98(o) || data_0210a23c == func_02058f98(o))) {
        vol = 0;
        func_0205966c(o, 0);
        if (flag == 1 && data_027e006c != NULL) {
            UnkCam_0205ec2c *cam = data_027e006c->cam;
            UnkVec_0205ec2c p(0, 0, 0);
            s32 d;
            if (cam != NULL) {
                UnkVec_0205ec2c t(cam->pos);
                p = t;
            }
            d = Dist_0205ec2c(&p, pos);
            if (d > 0xfa0000) {
                vol = 0xfa0;
            } else if (d < 0x3e8000) {
                vol = 0;
            } else {
                vol = (u16)(((d - 0x3e8000) / 3000 * 0xfa0) >> 12);
            }
            o->v6(vol);
        }
        func_020595ac(o, 0);
        if (vol < 0xfa0) {
            o->v13();
        } else {
            func_02028d7c(data_0210a610, func_02058f94(o));
        }
    }
}

}

#pragma thumb reset
