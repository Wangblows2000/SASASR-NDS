#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    s32 id;
    s32 val;
    u32 lo;
    u32 start;
    u32 hi;
} UnkPkt_02050b3c;

typedef struct {
    u8 pad0[8];
    u8 *type;
    UnkPkt_02050b3c *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_02050b3c;

extern u8 *data_027e0064;
extern void *data_027e018c;
extern u8 data_0210afe0[];
void func_0206c68c(void *, u32);
typedef struct { s32 p; } UnkVal_02050b3c;
void func_0206c1e8(UnkVal_02050b3c, u8);
void func_0206cf08(void *, UnkVar_w15 *);
void func_0206cf48(void *, UnkVar_w15 *, UnkVar_w15 *);
BOOL func_020751c8(void *);
s32 func_02042fb8(void *);
BOOL func_02015864(void *, u32);
void *func_02042ec8(void *);
s32 func_020442ec(void *, u32, void *);

#pragma thumb on
/* the handle is built in a 4-byte temporary first; each use costs one dead stack slot */
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    UnkVal_02050b3c t;
    t.p = a;
    *(UnkVal_02050b3c *)&v->a = t;
    v->b = b;
    func_0206c1e8(*(UnkVal_02050b3c *)&v->a, b);
}

void func_02050b3c(void *unused, UnkArg_02050b3c *arg) {
    UnkVar_w15 v;
    UnkVar_w15 a1, b1, a2, b2;
    UnkPkt_02050b3c *pkt = arg->pkt;
    u32 count;
    u32 hi;
    u32 lo;
    s32 id;
    u32 i;

    hi = pkt->hi;
    count = pkt->start;
    if (count >= hi) {
        func_0206c68c(arg->f14, count);
        return;
    }
    lo = pkt->lo;
    id = pkt->id;
    VarInit(&v, pkt->val, arg->type[1]);
    func_0206cf08(data_0210afe0, &v);
    func_0206c784(&v);
    for (i = 0; i < 0x40; i++) {
        if (!func_020751c8(data_027e0064 + 0x2ac + i * 0xc)) {
            continue;
        }
        if (func_02042fb8(data_027e018c) == 3 && func_02015864(data_027e0064 + 0x26c, i)) {
            if (func_02042ec8(data_027e018c) == 0) {
                continue;
            }
            if (id != func_020442ec(func_02042ec8(data_027e018c), i, 0)) {
                continue;
            }
            if (count >= lo && count < hi) {
                VarInit(&a1, arg->pkt->val, arg->type[1]);
                b1.b = 2;
                b1.a = i;
                func_0206cf48(data_0210afe0, &a1, &b1);
                func_0206c784(&b1);
                func_0206c784(&a1);
            }
            count++;
        } else {
            if (id != 0) {
                continue;
            }
            if (count >= lo && count < hi) {
                VarInit(&a2, arg->pkt->val, arg->type[1]);
                b2.b = 2;
                b2.a = i;
                func_0206cf48(data_0210afe0, &a2, &b2);
                func_0206c784(&b2);
                func_0206c784(&a2);
            }
            count++;
        }
    }
    func_0206c68c(arg->f14, count);
}
#pragma thumb reset
