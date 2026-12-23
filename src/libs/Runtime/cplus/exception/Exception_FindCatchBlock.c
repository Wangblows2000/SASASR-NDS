#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u32 f10;
    u32 f14;
} UnkStruct_020ea0a8_A;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    struct { u32 w[21]; } regs;
} UnkStruct_020ea0a8_B;

typedef struct {
    UnkStruct_020ea0a8_A a;
    UnkStruct_020ea0a8_B b;
} UnkStruct_020ea0a8;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    s32 fc;
} UnkSpec_020ea0a8;

typedef struct {
    u32 offset;
    u32 frameOfs;
    s32 adjust;
} UnkAct_020ea0a8;

int Exception_CurrentAction(UnkStruct_020ea0a8 *ctx);
int Exception_NextAction(UnkStruct_020ea0a8 *ctx);
const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out);
s32 Exception_DecodeSigned(const u8 *p, s32 *out);
void _ZSt9terminatev(void);
BOOL __throw_catch_compare(u32 a, u32 b, void *act);
BOOL Exception_IsInSpecification(u32 a, UnkSpec_020ea0a8 *s);
void Exception_HandleUnexpected(UnkStruct_020ea0a8_B *out, UnkStruct_020ea0a8_A *in, UnkSpec_020ea0a8 *s, u8 *p);

#pragma thumb on
u8 *Exception_FindCatchBlock(UnkStruct_020ea0a8_B *out, UnkStruct_020ea0a8_A *in, void *act) {
    UnkStruct_020ea0a8 ctx;
    UnkAct_020ea0a8 act12;
    UnkSpec_020ea0a8 spec;
    int state;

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
        case 12: {
            u8 *p = ctx.a.f8;
            act12.offset = p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24);
            Exception_DecodeSigned(Exception_DecodeUnsigned(p + 5, &act12.frameOfs), &act12.adjust);
            if (!__throw_catch_compare(out->f0, act12.offset, act)) {
                break;
            }
            goto done;
        }
        case 15:
            spec.fc = Exception_DecodeSigned(Exception_DecodeUnsigned(Exception_DecodeUnsigned(ctx.a.f8 + 1, &spec.f0), &spec.f4), (s32 *)&spec.f8);
            if (!Exception_IsInSpecification(out->f0, &spec)) {
                Exception_HandleUnexpected(out, in, &spec, ctx.a.f8);
            }
            break;
        case 1:
        case 14:
        default:
            _ZSt9terminatev();
            goto done;
        case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        case 9: case 10: case 11: case 13: case 16: case 17: case 18: case 19:
            break;
        }
        state = Exception_NextAction(&ctx);
    }
done:
    return ctx.a.f8;
}
#pragma thumb reset
