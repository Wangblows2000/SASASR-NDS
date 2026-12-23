// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Node {
    u32 f0;
    W20Node *next;
    W20Node *prev;
};

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};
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
extern "C" void UiVramQueue_AddPalette(void *src, u32 addr, u32 size, u32 key, BOOL f);
extern "C" void UiVramQueue_AddTexture(void *src, u32 addr, u32 size, u32 key, BOOL f);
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
