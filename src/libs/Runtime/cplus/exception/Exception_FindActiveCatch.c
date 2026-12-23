#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u32 f10;
    u32 f14;
} UnkStruct_020e9f6c_A;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 *fc;
    u32 f10;
    u32 f14;
    u8 *f18;
    struct { u32 w[21]; } regs;
} UnkStruct_020e9f6c_B;

typedef struct {
    UnkStruct_020e9f6c_A a;
    UnkStruct_020e9f6c_B b;
} UnkStruct_020e9f6c;

int Exception_CurrentAction(UnkStruct_020e9f6c *ctx);
int Exception_NextAction(UnkStruct_020e9f6c *ctx);
const u8 *Exception_DecodeSigned(const u8 *p, s32 *out);

#pragma thumb on
u32 *Exception_FindActiveCatch(UnkStruct_020e9f6c_B *out, UnkStruct_020e9f6c_A *in) {
    s32 off;
    UnkStruct_020e9f6c ctx;
    int state;
    u32 *e;

    ctx.a.f0 = in->f0;
    ctx.a.f4 = in->f4;
    ctx.a.f8 = in->f8;
    ctx.a.fc = in->fc;
    ctx.a.f10 = in->f10;
    ctx.a.f14 = in->f14;
    ctx.b.f0 = out->f0;
    ctx.b.f4 = out->f4;
    ctx.b.f8 = out->f8;
    ctx.b.fc = out->fc;
    ctx.b.f10 = out->f10;
    ctx.b.f14 = out->f14;
    ctx.b.f18 = out->f18;
    ctx.b.regs = out->regs;
    state = Exception_CurrentAction(&ctx);
    for (;;) {
        switch (state) {
        case 1:
        case 14:
        default:
            return NULL;
        case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        case 9: case 10: case 11: case 12: case 15: case 16: case 17: case 18:
            state = Exception_NextAction(&ctx);
            break;
        case 13: {
            u8 *base;
            s32 o;
            Exception_DecodeSigned(ctx.a.f8 + 1, &off);
            base = ctx.b.f18;
            o = off;
            e = (u32 *)(base + o);
            out->f0 = e[1];
            out->f4 = *(u32 *)(base + o);
            out->f8 = 0;
            out->fc = e;
            return e;
        }
        }
    }
}
#pragma thumb reset
