// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u8 pad0[0xc];
    void *fc;
    u32 f10;
    u32 f14;
    u32 f18;
    void *f1c;
    u32 f20;
    u8 pad24[4];
    u32 f28;
    u32 f2c;
} UnkRes_02066ca4;
typedef struct {
    u32 f0;
    u8 pad4[0x10];
    UnkRes_02066ca4 *f14;
} UnkRec_02066ca4;
struct UnkObj_02066ca4 {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    u8 padd0[0xdc - 0xd0];
    void *fdc;
    u8 pade0[0x11c - 0xe0];
    UnkRec_02066ca4 *f11c;
    u8 f120;
};
extern "C" void UiTexture_FreeVram(UnkObj_02066ca4 *o);
extern "C" BOOL UiRenderer_HasTexture(void *p, u32 id);
extern "C" UnkRes_02066ca4 *UiTextureList_FindTexture(void *, u32);
extern "C" void UiVramQueue_AddPalette(void *src, u32 addr, u32 size, u32 key, BOOL f);
extern "C" void UiVramQueue_AddTexture(void *src, u32 addr, u32 size, u32 key, BOOL f);
extern u8 gUiTextures[];
extern u32 (*NNS_GfdDefaultFuncAllocPlttVram)(u32 size, BOOL a, BOOL b);
extern u32 (*NNS_GfdDefaultFuncAllocTexVram)(u32 size, BOOL a, BOOL b);
#pragma thumb on
#pragma always_inline on
static inline void LoadPltt_02066ca4(UnkRes_02066ca4 *r, BOOL f) {
    u32 k;
    u32 addr;
    k = r->f14 = NNS_GfdDefaultFuncAllocPlttVram(r->f10, FALSE, FALSE);
    addr = (k & 0xffff) << 3;
    UiVramQueue_AddPalette(r->fc, addr, ((k & 0xffff0000) >> 16) << 3, k, f);
    r->f28 = addr;
}

static inline void LoadTex_02066ca4(UnkRes_02066ca4 *r, BOOL f) {
    u32 k;
    u32 addr;
    k = r->f18 = NNS_GfdDefaultFuncAllocTexVram(r->f20, FALSE, FALSE);
    addr = (k & 0xffff) << 3;
    UiVramQueue_AddTexture(r->f1c, addr, ((k & 0x7fff0000) >> 16) << 4, k, f);
    r->f2c = addr;
}

extern "C" void UiTexture_SwapTexture(UnkObj_02066ca4 *o, u32 id, BOOL flag) {
    UnkRes_02066ca4 *r;
    if (flag) {
        UiTexture_FreeVram(o);
    }
    if (o->f11c->f0 == id) {
        return;
    }
    if (!UiRenderer_HasTexture(o->fdc, id)) {
        return;
    }
    o->f11c->f0 = id;
    o->f11c->f14 = UiTextureList_FindTexture(gUiTextures, o->f11c->f0);
    o->b4 = 1;
    r = o->f11c->f14;
    if (r->f14 == 0) {
        LoadPltt_02066ca4(r, FALSE);
    }
    if (r->f18 == 0) {
        LoadTex_02066ca4(r, FALSE);
    }
    o->f120 = 1;
}
#pragma thumb reset
