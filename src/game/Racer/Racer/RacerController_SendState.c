// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_0202ca2c {
    fx32 x, y, z;
    Vec_0202ca2c() {}
    Vec_0202ca2c(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0202ca2c(const Vec_0202ca2c &o) : x(o.x), y(o.y), z(o.z) {}
};
typedef struct { fx32 m[9]; } Mtx_0202ca2c;
typedef struct { fx32 x, y, z, w; } Quat_0202ca2c;

typedef struct {
    u8 pad0[0x10];
    fx32 val;
} Sub_0202ca2c;

typedef struct {
    u8 pad0[4];
    Sub_0202ca2c a;
    u8 pad18[0x34 - 0x18];
    Sub_0202ca2c b;
    u8 pad48[0x64 - 0x48];
    u8 useB;
} Info_0202ca2c;

typedef struct {
    u8 pad0[0x10];
    Info_0202ca2c *info;
} Ctl_0202ca2c;

typedef struct {
    u8 pad0[0x108];
    s32 f108;
} Sub764_0202ca2c;

typedef struct {
    u8 pad0[4];
    Vec_0202ca2c pos;
    Mtx_0202ca2c mtx;
    u8 pad34[0x40 - 0x34];
    Ctl_0202ca2c *ctl;
    u8 pad44[0x120 - 0x44];
    u8 f120;
    u8 pad121[0x724 - 0x121];
    s32 f724;
    s32 f728;
    u8 pad72c[0x764 - 0x72c];
    Sub764_0202ca2c *f764;
    u8 pad768[0x814 - 0x768];
    s32 mode;
    u8 pad818[0x844 - 0x818];
    u8 f844;
    u8 f845;
    u8 pad846[0x858 - 0x846];
    u8 f858;
    u8 pad859;
    u8 f85a;
    u8 pad85b;
    s32 f85c;
    u8 pad860[0x874 - 0x860];
    s32 kind;
    s32 f878;
    u8 pad87c[0x894 - 0x87c];
    u8 f894;
    u8 f895;
    u8 f896;
    u8 pad897[0x938 - 0x897];
    s32 f938;
    s32 f93c;
    s32 f940;
    s32 f944;
    u8 f948;
    u8 pad949[0xa60 - 0x949];
    Vec_0202ca2c fa60;
    Vec_0202ca2c fa6c;
    u8 fa78;
    u8 pada79[0xba0 - 0xa79];
    s32 fba0;
    u8 padba4[0xbd8 - 0xba4];
    s32 fbd8;
} Kart_0202ca2c;

typedef struct {
    s32 time;
    Vec_0202ca2c pos;
    Vec_0202ca2c vel;
    Vec_0202ca2c acc;
    u16 rot[4];
    s32 f30;
    u32 a : 5;
    u32 b : 6;
    u32 c : 2;
    u32 d : 5;
    u32 e : 2;
    u32 f : 2;
    u32 g : 2;
    u32 h : 5;
    u32 i : 1;
    u32 j : 1;
    u32 k : 1;
    u32 l : 9;
    u32 m : 1;
    u32 n : 1;
    u32 o : 1;
    u32 p : 1;
    u32 q : 1;
    u32 r : 1;
} Rec_0202ca2c;

typedef struct {
    u8 pad0[4];
    Kart_0202ca2c *kart;
    Vec_0202ca2c prevPos;
    Vec_0202ca2c prevVel;
} Self_0202ca2c;

struct Hook_0202ca2c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void OnRecord(Rec_0202ca2c *rec, Kart_0202ca2c *kart);
};

typedef struct {
    u8 pad0[0x60];
    Hook_0202ca2c *hook;
} Ctx_0202ca2c;

extern "C" {
extern void *data_027e018c;
extern Ctx_0202ca2c *gRace;
void *NetManager_GetSession(void *);
Rec_0202ca2c *NetSession_GetPlayerData(void *, s32);
s32 NetSession_GetStartTime(void *);
void Quat_FromMtx33(Quat_0202ca2c *q, const Mtx_0202ca2c *m);
void Quat_Pack(u16 *out, Quat_0202ca2c *q);
void RacerController_SendState(Self_0202ca2c *self);
}

static inline void Sub_0202ca2c_(const Vec_0202ca2c *a, const Vec_0202ca2c *b, Vec_0202ca2c *out)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#pragma thumb on

void RacerController_SendState(Self_0202ca2c *self)
{
    Mtx_0202ca2c m;
    Quat_0202ca2c q1;
    Rec_0202ca2c *rec;
    Kart_0202ca2c *kart;
    u32 now;
    s32 v;
    Info_0202ca2c *info;
    Sub_0202ca2c *sub;

    rec = NetSession_GetPlayerData(NetManager_GetSession(data_027e018c), self->kart->fba0);
    now = *(u32 *)0x02fffc3c;
    rec->time = now - NetSession_GetStartTime(NetManager_GetSession(data_027e018c));
    rec->pos = self->kart->pos;
    rec->vel = self->kart->fa60;
    rec->acc = self->kart->fa6c;
    rec->i = self->kart->f120;
    rec->j = self->kart->f85a;
    rec->k = self->kart->f844;
    rec->m = self->kart->f845;
    rec->n = self->kart->fa78;
    rec->p = (self->kart->mode == 2 || self->kart->mode == 1);
    rec->q = (self->kart->mode == 1);
    rec->a = self->kart->kind > 10 ? self->kart->f93c : self->kart->f938;
    rec->b = self->kart->kind > 10 ? self->kart->f940 : 0x3f;
    rec->c = self->kart->kind > 10 ? self->kart->f944 : self->kart->f878;
    rec->o = self->kart->kind > 10 ? self->kart->f948 : self->kart->f858;
    rec->d = self->kart->kind > 10 ? 30 - self->kart->kind : 0;
    rec->e = self->kart->kind > 10 ? self->kart->f894 : self->kart->fba0;
    rec->f = self->kart->kind > 10 ? self->kart->f895 : self->kart->fba0;
    rec->g = self->kart->kind > 10 ? self->kart->f896 : self->kart->fba0;
    rec->r = (self->kart->fbd8 != 0);
    v = self->kart->f85c;
    if (self->kart->mode == 1) {
        v = self->kart->f728 + 1;
    } else if (self->kart->mode == 2) {
        v = self->kart->f724 + 1;
    }
    if (v > 0x1ff) {
        v = 0x1df;
    }
    rec->l = v;
    kart = self->kart;
    rec->h = kart->f764->f108;
    info = kart->ctl->info;
    sub = info->useB ? &info->b : &info->a;
    rec->f30 = sub->val;
    if (gRace->hook != NULL) {
        gRace->hook->OnRecord(rec, self->kart);
    }
    Vec_0202ca2c d(rec->pos.x - self->prevPos.x, rec->pos.y - self->prevPos.y, rec->pos.z - self->prevPos.z);
    rec->vel = *(Vec_0202ca2c *)&d;
    self->prevPos = rec->pos;
    Vec_0202ca2c d2(rec->vel.x - self->prevVel.x, rec->vel.y - self->prevVel.y, rec->vel.z - self->prevVel.z);
    rec->acc = *(Vec_0202ca2c *)&d2;
    self->prevVel = rec->vel;
    Quat_0202ca2c q0;
    m = self->kart->mtx;
    Quat_FromMtx33(&q1, &m);
    Quat_FromMtx33(&q0, &m);
    Quat_Pack(rec->rot, &q0);
}

#pragma thumb reset
