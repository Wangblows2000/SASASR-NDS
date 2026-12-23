#include <nitro/types.h>
#include <w1/handle.h>

typedef struct {
    u8 pad0[0x18];
    u32 texAddr;    /* 0x18 */
    u32 plttAddr;   /* 0x1c */
} Tex_0203c4e0;

typedef struct {
    Tex_0203c4e0 *tex;  /* 0x00 */
    u32 dlSize;         /* 0x04 */
    u32 *buf;           /* 0x08 */
    u8 *curCmd;         /* 0x0c */
    u32 *curParam;      /* 0x10 */
    u32 *bottom;        /* 0x14 */
} UnkStruct_021151c8;

extern char data_02107efc[];
extern char data_02107f04[];
extern UnkStruct_021151c8 sShadowResources;
extern u8 sShadowDisplayListInfo[];

u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
Tex_0203c4e0 *Texture_Load(UnkStruct_Handle4 a, const char *b, u32 c, u32 d, u32 e);
void Texture_UploadTo(Tex_0203c4e0 *p, u32 texKey, u32 plttKey);
void *_Znam(u32 size);
void G3_BeginMakeDL(void *dl, u32 *buf, u32 size);
void G3C_TexImageParam(void *dl, s32 fmt, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u32 addr);
void G3C_TexPlttBase(void *dl, u32 addr, s32 fmt);
void G3C_Begin(void *dl, s32 prim);
void G3C_TexCoord(void *dl, fx32 s, fx32 t);
void G3C_Vtx10(void *dl, fx32 x, fx32 y, fx32 z);
void G3C_VtxXZ(void *dl, fx32 x, fx32 y);
void G3C_End(void *dl);
u32 G3_EndMakeDL(void *dl);
void DC_FlushRange(const void *p, u32 size);

#pragma thumb on

void EntityShadow_LoadResources(void)
{
    UnkStruct_Handle4 h;
    s32 id;

    *(s32 *)&id = -1;   /* address-taken: keeps its (dead) stack slot */
    h.v = NameHash_FromString(&h, data_02107efc);
    sShadowResources.tex = Texture_Load(h, data_02107f04, 6, 0, id);
    Texture_UploadTo(sShadowResources.tex, 0, 0);
    sShadowResources.buf = _Znam(0x200);
    G3_BeginMakeDL(sShadowDisplayListInfo, sShadowResources.buf, 0x200);
    G3C_TexImageParam(sShadowDisplayListInfo, 6, 1, 2, 2, 0, 0, 0, sShadowResources.tex->texAddr);
    G3C_TexPlttBase(sShadowDisplayListInfo, sShadowResources.tex->plttAddr, 6);
    G3C_Begin(sShadowDisplayListInfo, 1);
    G3C_TexCoord(sShadowDisplayListInfo, 0, 0);
    G3C_Vtx10(sShadowDisplayListInfo, -0x1000, 0x80, -0x1000);
    G3C_TexCoord(sShadowDisplayListInfo, 0x20000, 0);
    G3C_VtxXZ(sShadowDisplayListInfo, 0x1000, -0x1000);
    G3C_TexCoord(sShadowDisplayListInfo, 0x20000, 0x20000);
    G3C_VtxXZ(sShadowDisplayListInfo, 0x1000, 0x1000);
    G3C_TexCoord(sShadowDisplayListInfo, 0, 0x20000);
    G3C_VtxXZ(sShadowDisplayListInfo, -0x1000, 0x1000);
    G3C_End(sShadowDisplayListInfo);
    sShadowResources.dlSize = G3_EndMakeDL(sShadowDisplayListInfo);
    DC_FlushRange(sShadowResources.bottom, sShadowResources.dlSize);
}

#pragma thumb reset
