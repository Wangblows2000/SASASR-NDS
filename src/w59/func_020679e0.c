// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct {
    s32 scale;
    s32 f4;
    s32 cur;
} UnkState_020679e0;
extern UnkState_020679e0 data_0211aea8;
extern s32 data_0211aef4[16];
extern s32 data_0211aeb4[16];
void func_020ce800(const s32 *m);
static inline s32 FxMul_020679e0(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}
void func_020679e0(s32 v) {
    s32 s;
    if (v == data_0211aea8.cur) {
        return;
    }
    data_0211aea8.cur = v;
    s = data_0211aea8.scale;
    data_0211aeb4[0] = FxMul_020679e0(data_0211aef4[0], s);
    data_0211aeb4[5] = FxMul_020679e0(data_0211aef4[5], s);
    data_0211aeb4[10] = FxMul_020679e0(data_0211aef4[10], s);
    data_0211aeb4[12] = FxMul_020679e0(data_0211aef4[12], s);
    data_0211aeb4[13] = FxMul_020679e0(data_0211aef4[13], s);
    data_0211aeb4[14] = FxMul_020679e0(data_0211aef4[14], s);
    data_0211aeb4[15] = FxMul_020679e0(data_0211aef4[15], s);
    *(vu32 *)0x04000440 = 0;
    func_020ce800(data_0211aeb4);
    if (data_0211aea8.scale > 0x20) {
        data_0211aea8.scale -= 0x20;
    }
}
