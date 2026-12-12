#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    u32 idx;
} UnkPkt_0205363c;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_0205363c *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_0205363c;

typedef struct { s32 p; } UnkVal_0205363c;

extern u8 *data_027e0064;
u64 func_02075330(void *);
void func_02051a78(u64, char *);
s32 func_0206c9d4(const char *, s32);
void func_0206c1e8(UnkVal_0205363c, u8);

#pragma thumb on
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    v->a = a;
    v->b = b;
    func_0206c1e8(*(UnkVal_0205363c *)&v->a, b);
}

static inline void IdToStr(u64 id, char *buf) {
    char *b = buf;
    if (id != 0) {
        func_02051a78(id, b);
    } else {
        b[0] = 0;
    }
}

void func_0205363c(void *unused, UnkArg_0205363c *arg)
{
    if (arg->mode > 0 && arg->pkt->idx < 0x40) {
        u64 id = func_02075330(data_027e0064 + 0x2ac + arg->pkt->idx * 0xc);
        if (id == 0) {
            id = *(u64 *)(data_027e0064 + arg->pkt->idx * 0x14 + 0x5cc);
        }
        char buf[0x14] = {0};
        UnkVar_w15 v;
        IdToStr(id, buf);
        VarInit(&v, func_0206c9d4(buf, 0x10) + 2, 5);
        func_0206c61c(arg->f14, &v);
        func_0206c784(&v);
    } else {
        u64 id = *(u64 *)(data_027e0064 + 0x5c4);
        char buf[0x10] = {0};
        UnkVar_w15 v;
        func_02051a78(id, buf);
        VarInit(&v, func_0206c9d4(buf, 0x10) + 2, 5);
        func_0206c61c(arg->f14, &v);
        func_0206c784(&v);
    }
}
#pragma thumb reset
