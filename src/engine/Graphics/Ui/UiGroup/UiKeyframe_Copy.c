// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u16 f1c;
    u16 f1e;
    u32 f20;
    u32 f24;
} UnkStruct_02061cc4;

#pragma thumb on
void UiKeyframe_Copy(UnkStruct_02061cc4 *d, const UnkStruct_02061cc4 *s) {
    d->f0 = s->f0;
    d->f4 = s->f4;
    d->f8 = s->f8;
    d->f9 = s->f9;
    d->fa = s->fa;
    d->fb = s->fb;
    d->fc = s->fc;
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1c = s->f1c;
    d->f1e = s->f1e;
    d->f20 = s->f20;
    d->f24 = s->f24;
}
#pragma thumb reset
