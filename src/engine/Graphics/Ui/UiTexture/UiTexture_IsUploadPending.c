// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u8 pad0[0x14];
    u32 f14;
    u32 f18;
} UnkSub_02066eb8;
typedef struct {
    u8 pad0[0x14];
    UnkSub_02066eb8 *f14;
} UnkRec_02066eb8;
typedef struct {
    u8 pad0[0x11c];
    UnkRec_02066eb8 *f11c;
    u8 f120;
    u8 f121;
} UnkObj_02066eb8;
extern "C" BOOL UiVramQueue_IsTextureQueued(u32 k);
extern "C" BOOL UiVramQueue_IsPaletteQueued(u32 k);
#pragma thumb on
extern "C" u8 UiTexture_IsUploadPending(UnkObj_02066eb8 *o) {
    UnkSub_02066eb8 *s = o->f11c->f14;
    BOOL a = UiVramQueue_IsTextureQueued(s->f18);
    BOOL b = UiVramQueue_IsPaletteQueued(s->f14);
    if (a || b) {
        o->f121 = 1;
    } else {
        o->f121 = 0;
    }
    return o->f121;
}
#pragma thumb reset
