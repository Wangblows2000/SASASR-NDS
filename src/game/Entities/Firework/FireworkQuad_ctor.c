#include <nitro/types.h>

typedef struct { u32 v; } UnkHash;

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
} UnkRes_0200f828;

typedef struct {
    u8 pad0[8];
    void *f8;
    u8 padc[8];
} UnkDL_0200f828;

typedef struct {
    void *f0;
    UnkRes_0200f828 *f4;
    u32 f8;
    UnkDL_0200f828 dl;
} UnkGlobal_0200f828;

typedef struct {
    void *vtbl;
    u8 b4;
    u8 pad5[3];
    s32 f8;
    s16 hc;
    u8 be;
    u8 bf;
    s32 f10;
    s32 f14;
    s32 f18;
    s16 h1c;
    u8 pad1e[2];
    s32 f20;
    s32 f24;
} UnkStruct_0200f828;

extern u8 FireworkQuad_vtable[];
extern UnkGlobal_0200f828 sFireworkResources;
extern u32 sFireworkTextureWidthGuard;
extern u32 sFireworkTextureHeightGuard;
extern s32 kFireworkTextureSizeS;
extern s32 kFireworkTextureSizeT;
extern s32 sFireworkTextureWidth;
extern s32 sFireworkTextureHeight;
extern const char data_02103fe0[];
extern u8 data_02103fe8[];

u32 NameHash_FromString(UnkHash *h, const char *s);
UnkRes_0200f828 *Texture_Load(UnkHash h, void *b, s32 c, s32 d, s32 e);
void Texture_UploadTo(UnkRes_0200f828 *r, s32 a, s32 b);
void *_Znam(u32 size);
void G3_BeginMakeDL(UnkDL_0200f828 *dl, void *buf, u32 size);
void G3C_TexImageParam(UnkDL_0200f828 *dl, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);
void G3C_TexPlttBase(UnkDL_0200f828 *dl, u32 a, s32 b);
void G3C_Begin(UnkDL_0200f828 *dl, s32 a);
void G3C_TexCoord(UnkDL_0200f828 *dl, s32 a, s32 b);
void G3C_Vtx10(UnkDL_0200f828 *dl, s32 a, s32 b, s32 c);
void G3C_VtxXY(UnkDL_0200f828 *dl, s32 a, s32 b);
void G3C_End(UnkDL_0200f828 *dl);
u32 G3_EndMakeDL(UnkDL_0200f828 *dl);
void DC_FlushRange(void *addr, u32 size);

static inline void SetU(u32 *out, u32 v) {
    *out = v;
}

#pragma thumb on
UnkStruct_0200f828 *FireworkQuad_ctor(UnkStruct_0200f828 *self) {
    UnkHash h;
    s32 none;
    s32 x;
    s32 y;
    s32 m1;
    s32 one;

    self->b4 = 1;
    self->f8 = -1;
    self->hc = -1;
    self->vtbl = FireworkQuad_vtable;
    self->be = 0;
    self->f24 = 0x1000;
    self->bf = 1;
    self->f10 = 0;
    self->f14 = 0;
    self->f18 = 0;
    self->h1c = 0;
    self->f20 = 0;
    if (sFireworkResources.f4 == NULL) {
        if (!(sFireworkTextureWidthGuard & 1)) {
            sFireworkTextureWidth = 8 << kFireworkTextureSizeS;
            sFireworkTextureWidthGuard |= 1;
        }
        if (!(sFireworkTextureHeightGuard & 1)) {
            sFireworkTextureHeight = 8 << kFireworkTextureSizeT;
            sFireworkTextureHeightGuard |= 1;
        }
        SetU((u32 *)&none, -1);
        h.v = NameHash_FromString(&h, data_02103fe0);
        sFireworkResources.f4 = Texture_Load(h, data_02103fe8, 6, 0, none);
        Texture_UploadTo(sFireworkResources.f4, 0, 0);
        sFireworkResources.f0 = _Znam(0x200);
        G3_BeginMakeDL(&sFireworkResources.dl, sFireworkResources.f0, 0x200);
        G3C_TexImageParam(&sFireworkResources.dl, 6, 1, kFireworkTextureSizeS, kFireworkTextureSizeT, 0, 0, 0, sFireworkResources.f4->f18);
        G3C_TexPlttBase(&sFireworkResources.dl, sFireworkResources.f4->f1c, 6);
        G3C_Begin(&sFireworkResources.dl, 1);
        G3C_TexCoord(&sFireworkResources.dl, 0, 0);
        m1 = -0x1000;
        G3C_Vtx10(&sFireworkResources.dl, m1, m1, 0);
        x = sFireworkTextureWidth << 12;
        G3C_TexCoord(&sFireworkResources.dl, x, 0);
        one = 0x1000;
        G3C_VtxXY(&sFireworkResources.dl, one, m1);
        y = sFireworkTextureHeight << 12;
        G3C_TexCoord(&sFireworkResources.dl, x, y);
        G3C_VtxXY(&sFireworkResources.dl, one, one);
        G3C_TexCoord(&sFireworkResources.dl, 0, y);
        G3C_VtxXY(&sFireworkResources.dl, m1, one);
        G3C_End(&sFireworkResources.dl);
        sFireworkResources.f8 = G3_EndMakeDL(&sFireworkResources.dl);
        DC_FlushRange(sFireworkResources.dl.f8, sFireworkResources.f8);
    }
    return self;
}
#pragma thumb reset
