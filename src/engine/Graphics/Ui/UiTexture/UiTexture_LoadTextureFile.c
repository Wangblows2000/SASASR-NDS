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
} UnkRes_02066d74;
typedef struct {
    u32 f0;
    u8 pad4[0x10];
    UnkRes_02066d74 *f14;
} UnkRec_02066d74;
struct UnkObj_02066d74 {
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
    UnkRec_02066d74 *f11c;
    u8 f120;
};
extern "C" void UiTexture_FreeVram(UnkObj_02066d74 *o);
extern "C" BOOL UiRenderer_HasTexture(void *p, u32 id);
extern "C" UnkRes_02066d74 *UiTextureList_FindTexture(void *, u32);
extern "C" void UiVramQueue_AddPalette(void *src, u32 addr, u32 size, u32 key, BOOL f);
extern "C" void UiVramQueue_AddTexture(void *src, u32 addr, u32 size, u32 key, BOOL f);
extern u8 gUiTextures[];
extern char data_0210ae58[];
extern char data_0210ae60[];
extern u8 gHeapUseTemp;
extern "C" void String_Concat(char *dst, const char *name, const char *ext);
extern "C" void Heap_Push(s32 x);
extern "C" void Heap_Pop(void);
extern "C" void UiFile_Load(const char *path, void **data, u32 *size, s32 x);
extern "C" void UiFile_LoadCompressed(const char *path, void **data, u32 *size, s32 x);
extern "C" void DC_FlushRange(void *p, u32 size);
extern u32 (*NNS_GfdDefaultFuncAllocPlttVram)(u32 size, BOOL a, BOOL b);
extern u32 (*NNS_GfdDefaultFuncAllocTexVram)(u32 size, BOOL a, BOOL b);
#pragma thumb on
#pragma always_inline on
static inline void LoadPltt_02066d74(UnkRes_02066d74 *r, BOOL f) {
    u32 k;
    u32 addr;
    k = r->f14 = NNS_GfdDefaultFuncAllocPlttVram(r->f10, FALSE, FALSE);
    addr = (k & 0xffff) << 3;
    UiVramQueue_AddPalette(r->fc, addr, ((k & 0xffff0000) >> 16) << 3, k, f);
    r->f28 = addr;
}

static inline void LoadTex_02066d74(UnkRes_02066d74 *r, BOOL f) {
    u32 k;
    u32 addr;
    k = r->f18 = NNS_GfdDefaultFuncAllocTexVram(r->f20, FALSE, FALSE);
    addr = (k & 0xffff) << 3;
    UiVramQueue_AddTexture(r->f1c, addr, ((k & 0x7fff0000) >> 16) << 4, k, f);
    r->f2c = addr;
}

extern "C" void UiTexture_LoadTextureFile(UnkObj_02066d74 *o, const char *name, BOOL flag) {
    UnkRes_02066d74 *r;
    if (flag) {
        UiTexture_FreeVram(o);
    }
    r = o->f11c->f14;
    if (r == 0) {
        return;
    }
    {
        char pltt[0x100];
        char tex[0x100];
        String_Concat(pltt, name, data_0210ae58);
        String_Concat(tex, name, data_0210ae60);
        Heap_Push(1);
        gHeapUseTemp = 1;
        UiFile_Load(pltt, &r->fc, &r->f10, 0);
        UiFile_LoadCompressed(tex, &r->f1c, &r->f20, 0);
        Heap_Pop();
        DC_FlushRange(r->fc, r->f10);
        DC_FlushRange(r->f1c, r->f20);
        LoadPltt_02066d74(r, TRUE);
        LoadTex_02066d74(r, TRUE);
        o->b4 = 1;
        o->f120 = 1;
        gHeapUseTemp = 0;
    }
}
#pragma thumb reset
