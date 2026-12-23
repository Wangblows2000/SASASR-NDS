// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct Font_02068574 Font_02068574;
typedef struct Glyph_02068574 Glyph_02068574;
typedef union MtxFx33 MtxFx33;
typedef struct Mtx_02068574 Mtx_02068574;
typedef struct Pt_02068574 Pt_02068574;
typedef struct Style_02068574 Style_02068574;
typedef struct UiColor UiColor;
typedef struct UiDrawLayer UiDrawLayer;
typedef struct UiDrawList UiDrawList;
typedef struct UiFileBuffer UiFileBuffer;
typedef struct UiFont UiFont;
typedef struct UiGlyph UiGlyph;
typedef struct UiGroup UiGroup;
typedef struct UiGroupDef UiGroupDef;
typedef struct UiKernPair UiKernPair;
typedef struct UiKeyframe UiKeyframe;
typedef struct UiKeyframeBank UiKeyframeBank;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiListNode UiListNode;
typedef struct UiMapNode UiMapNode;
typedef struct UiObject UiObject;
typedef struct UiObjectDef UiObjectDef;
typedef struct UiObjectDefBlock UiObjectDefBlock;
typedef struct UiObjectDefList UiObjectDefList;
typedef struct UiPackage UiPackage;
typedef struct UiPoint UiPoint;
typedef struct UiPointer UiPointer;
typedef struct UiPointerDef UiPointerDef;
typedef struct UiQuad UiQuad;
typedef struct UiScene UiScene;
typedef struct UiSceneEntry UiSceneEntry;
typedef struct UiSceneRes UiSceneRes;
typedef struct UiScissor UiScissor;
typedef struct UiScissorDef UiScissorDef;
typedef struct UiStringBlock UiStringBlock;
typedef struct UiStringTable UiStringTable;
typedef struct UiTextDef UiTextDef;
typedef struct UiVertex UiVertex;
typedef struct Z_02068574 Z_02068574;

typedef s32 fx32;

union MtxFx33 {
    /* 000 */ struct { fx32 _00, _01, _02, _10, _11, _12, _20, _21, _22; };
    /* 000 */ fx32 m[3][3];
    /* 000 */ fx32 a[9];
};

typedef u32 StringKey;

struct UiColor {
    /* 000 */ u8 r;
    /* 001 */ u8 g;
    /* 002 */ u8 b;
    /* 003 */ u8 a;
};

struct UiMapNode {
    /* 000 */ s32 height;
    /* 004 */ UiMapNode *left;
    /* 008 */ UiMapNode *right;
    /* 00c */ UiMapNode *parent;
    /* 010 */ StringKey key;  /* set after construction */
};

struct UiDrawList {
    /* 000 */ UiListNode *head;
    /* 004 */ UiListNode *tail;
    /* 008 */ u32 count;
};

struct UiDrawLayer {
    /* 000 */ UiMapNode mapNode;  /* key 0 = the default layer inside the manager */
    /* 014 */ UiDrawList lists[2];  /* sorted by layer, depth, key (seg25) */
};

struct UiFileBuffer {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ void *data;  /* 00 */
    /* 008 */ u32 size;
    /* 00c */ void *request;  /* always 0, passed to the empty async hooks 02060f98/02060f9c */
};

struct UiFont {
    /* 000 */ StringKey key;
    /* 004 */ u16 glyphCount;
    /* 006 */ u16 kernCount;
    /* 008 */ UiGlyph *glyphs;  /* sorted by code */
    /* 00c */ UiKernPair *kernPairs;
    /* 010 */ u32 unk_10;  /* 0 */
    /* 014 */ s32 lineHeight;  /* pixels added per line by the drawing code of seg25 */
    /* 018 */ u32 unk_18;  /* 10h in HUD_EN.dat */
    /* 01c */ u32 unk_1c;  /* 15h in HUD_EN.dat */
};

struct UiGlyph {
    /* 000 */ StringKey textureKey;
    /* 004 */ u16 code;  /* UTF-16; FFFFh = glyph for unknown characters */
    /* 006 */ u16 u;  /* position in the texture, pixels */
    /* 008 */ u16 v;
    /* 00a */ u16 width;
    /* 00c */ u16 height;
    /* 00e */ s16 offsetX;
    /* 010 */ s16 advance;
    /* 012 */ s16 ascent;  /* top of the glyph above the base line */
    /* 014 */ s16 hasImage;  /* 0 for blanks */
    /* 016 */ u16 pad_16;
};

struct UiKeyframe {
    /* 000 */ StringKey key;  /* name: KEYFRAME_0 = 5e391a57, KEYFRAME_1 = e2be7156, KEYFRAME_2 = e33aacae, KEYFRAME_3 = 60b3298d, KEYFRAME_4 = 28c201e8, KEYFRAME_5 = 76a32e3b, KEYFRAME_6 = bd58e5bb, KEYFRAME_8 = 35e134fe, or ANIMIN_START, OFF and so on */
    /* 004 */ u32 frame;  /* time in frames */
    /* 008 */ u8 r;
    /* 009 */ u8 g;
    /* 00a */ u8 b;
    /* 00b */ u8 a;  /* 0 = invisible, 255 = opaque */
    /* 00c */ fx32 x;
    /* 010 */ fx32 y;
    /* 014 */ fx32 scaleX;  /* the drawing code multiplies the track size by it */
    /* 018 */ fx32 scaleY;
    /* 01c */ u16 unk_1c;  /* copied, 0 in every file */
    /* 01e */ u16 isShown;  /* 0 or 1; not interpolated, the next key's value is taken when its frame is reached */
    /* 020 */ fx32 rotation;  /* radians for the group matrix; not 0 in 41 of 6632 keyframes */
    /* 024 */ s32 depth;  /* second sort key of the draw list, added to the parent's; 0 in every file */
};

struct UiListNode {
    /* 000 */ UiObject *object;
    /* 004 */ UiListNode *next;
    /* 008 */ UiListNode *prev;
};

struct UiPoint {
    /* 000 */ s32 x;
    /* 004 */ s32 y;
};

struct UiQuad {
    /* 000 */ UiPoint corners[4];  /* pixels: left top, right top, right bottom, left bottom; -1 = none */
    /* 020 */ u8 isVisible;
    /* 021 */ u8 pad_21;
    /* 022 */ u16 layer;
};

struct UiObject {
    /* 000 */ void *vtable;
    /* 004 */ UiMapNode mapNode;  /* in gUiObjects */
    /* 018 */ UiListNode drawNode;  /* in drawLayer */
    /* 024 */ UiListNode updateNode;  /* in gUiSceneManager +4 head, +8 tail */
    /* 030 */ UiKeyframe current;  /* evaluated values; code writes here together with lockedChannels */
    /* 058 */ u32 interpolation;  /* UiInterpolation */
    /* 05c */ s32 startFrame;
    /* 060 */ s32 endFrame;
    /* 064 */ s32 loopFrame;  /* start != end: a loop continues here; start == end: turning point of the ping-pong */
    /* 068 */ s32 currentFrame;  /* moves by one per update */
    /* 06c */ StringKey queuedStartKeys[4];  /* +6c..+c0: animations of other objects started when this one ends */
    /* 07c */ StringKey queuedEndKeys[4];
    /* 08c */ StringKey queuedLoopKeys[4];
    /* 09c */ StringKey queuedObjectKeys[4];
    /* 0ac */ s32 queuedLoopCounts[4];
    /* 0bc */ u8 queuedInterpolations[4];
    /* 0c0 */ s16 queuedCount;
    /* 0c2 */ s16 loopsLeft;  /* 1 = endless; some copies use u16 */
    /* 0c4 */ u8 hasQueued;  /* no code of this segment sets it to 1 */
    /* 0c5 */ u8 pad_c5[3];
    /* 0c8 */ u32 pingPongPhase;  /* 0 start to loopFrame, 1 loopFrame to end */
    /* 0cc */ u16 isShownByKeyframe;  /* copy of current.isShown */
    /* 0ce */ u8 isVisible : 1;  /* Show / Hide */
    /* 0ce */ u8 isInDrawList : 1;
    /* 0ce */ u8 isInUpdateList : 1;
    /* 0ce */ u8 isPlaying : 1;
    /* 0ce */ u8 isDirty : 1;  /* geometry must be built again */
    /* 0ce */ u8 isDisabled : 1;  /* may not enter the lists */
    /* 0ce */ u8 screen : 2;  /* gUiCreateScreen: 0 top, 1 bottom screen; 1 selects list 0 of the draw layer, other values list 1 */
    /* 0cf */ u8 lockedChannels;  /* UiChannelFlags */
    /* 0d0 */ UiObjectDef *def;
    /* 0d4 */ UiKeyframeTrack *track;
    /* 0d8 */ UiGroup *parent;
    /* 0dc */ UiPackage *package;  /* set by text, texture and particles only */
    /* 0e0 */ UiObject *scissor;  /* SCIS object; its dirty bit is inherited */
    /* 0e4 */ UiObject *pointer;  /* PNTR object */
    /* 0e8 */ UiScene *scene;  /* +2d of the scene = paused */
    /* 0ec */ UiDrawLayer *drawLayer;
    /* 0f0 */ StringKey drawLayerKey;
    /* 0f4 */ UiObject *nextSibling;
    /* 0f8 */ UiQuad bounds;
};

struct UiGroup {
    /* 000 */ UiObject base;
    /* 11c */ UiGroupDef *groupDef;
    /* 120 */ UiObject **children;  /* groupDef->childCount pointers, may hold null */
    /* 124 */ MtxFx33 matrix;  /* 124..154 is used as an MtxFx43; row vectors, pixels in fx32 */
    /* 148 */ fx32 translationX;  /* rounded to whole pixels before the parent matrix is applied */
    /* 14c */ fx32 translationY;
    /* 150 */ fx32 translationZ;  /* 0 */
    /* 154 */ UiColor color;  /* own colour times the colour of the parents; written back to current.r..a when there is a parent */
};

struct UiGroupDef {
    /* 000 */ StringKey trackKey;
    /* 004 */ StringKey pointerKey;  /* 0 in every file */
    /* 008 */ UiKeyframeTrack *track;  /* run time */
    /* 00c */ UiObject *pointer;  /* run time */
    /* 010 */ s32 layer;  /* 100 in nearly all files, otherwise 150..255 */
    /* 014 */ fx32 pivotX;  /* added to the position before rotation and scale */
    /* 018 */ fx32 pivotY;
    /* 01c */ u32 childCount;
    /* 020 */ StringKey *childKeys;
};

struct UiKernPair {
    /* 000 */ u16 first;
    /* 002 */ u16 second;
    /* 004 */ s32 offset;
};

struct UiKeyframeBank {
    /* 000 */ s32 count;
    /* 004 */ UiKeyframeTrack *tracks;  /* sorted by key; the word behind the count of the KFRM block */
};

struct UiKeyframeTrack {
    /* 000 */ StringKey key;  /* same key as the object in most files */
    /* 004 */ void *keyframes;  /* UiKeyframe, UiGouraudKeyframe or UiParticleKeyframe array, sorted by frame */
    /* 008 */ u16 count;
    /* 00a */ u16 type;  /* UiKeyframeTrackType */
    /* 00c */ fx32 width;  /* unscaled size of the object as a fraction of the screen */
    /* 010 */ fx32 height;
};

struct UiObjectDef {
    /* 000 */ StringKey key;
    /* 004 */ u32 type;  /* UiObjectType */
    /* 008 */ void *params;  /* UiGroupDef, UiGouraudRectDef ... */
    /* 00c */ UiPackage *package;  /* written when the block is loaded */
};

struct UiObjectDefBlock {
    /* 000 */ UiObjectDefBlock *next;
    /* 004 */ UiObjectDefBlock *prev;
    /* 008 */ s32 count;
    /* 00c */ UiObjectDef defs[1];  /* sorted by key */
};

struct UiObjectDefList {
    /* 000 */ UiObjectDefBlock *head;  /* newest block first: a language block hides the common one */
    /* 004 */ UiObjectDefBlock *tail;
};

struct UiStringTable {
    /* 000 */ UiStringBlock *head;  /* 04 */
    /* 004 */ UiStringBlock *tail;
};

struct UiPackage {
    /* 000 */ u8 isRegistered;  /* blocks registered, UiPackageManager_FinishLoad then only waits for the queue */
    /* 001 */ u8 hasBlocks;  /* set after registering; Unload only unregisters when set */
    /* 002 */ u8 pad_2[2];
    /* 004 */ UiFileBuffer dat;  /* <dir>.dat, LZ */
    /* 014 */ u8 pad_14[0x8];
    /* 01c */ UiFileBuffer gpu;  /* never loaded; no .gpu file exists in the game */
    /* 02c */ u8 pad_2c[0x8];
    /* 034 */ UiFileBuffer langRel;
    /* 044 */ u8 pad_44[0x8];
    /* 04c */ char gpuPath [0x12c];
    /* 178 */ char langGpuPath [0x12c];
    /* 2a4 */ UiStringTable strings;
    /* 2ac */ UiKeyframeBank keyframes;  /* {count, tracks*} */
    /* 2b4 */ UiObjectDefList objects;  /* {head, tail} */
};

struct UiPointer {
    /* 000 */ UiObject base;
    /* 11c */ u8 pad_11c[0x40];
    /* 15c */ UiPointerDef *pointerDef;
};

struct UiPointerDef {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 trackKey;  /* 00 */
    /* 008 */ UiKeyframeTrack *track;
    /* 00c */ s32 layer;
    /* 010 */ fx32 pivotX;
    /* 014 */ fx32 pivotY;
};

struct UiScene {
    /* 000 */ s32 height;  /* AVL node of gUiSceneManager.sceneRoot */
    /* 004 */ UiScene *left;
    /* 008 */ UiScene *right;
    /* 00c */ UiScene *parent;
    /* 010 */ void *objectMemory;  /* one block for all objects of the scene */
    /* 014 */ u32 unk_14;  /* not set by the constructor, no user */
    /* 018 */ u32 objectMemorySize;
    /* 01c */ UiSceneRes *res;
    /* 020 */ StringKey key;
    /* 024 */ u32 *objectCount;  /* = &res->objectCount */
    /* 028 */ UiSceneEntry *entries;
    /* 02c */ u8 isLoaded;  /* objects exist */
    /* 02d */ u8 isAnimPaused;  /* read by UiObject_Update 02063604 */
    /* 02e */ u8 pad_2e[2];
    /* 030 */ UiPackage *package;  /* gUiCurrentPackage at construction */
};

struct UiSceneRes {
    /* 000 */ StringKey key;
    /* 004 */ u32 objectCount;
    /* 008 */ u32 unk_8;  /* 0 in all files */
    /* 00c */ StringKey *objectKeys;
    /* 010 */ fx32 width;  /* 256.0 (one scene 341.33); not read here */
    /* 014 */ fx32 height;  /* 192.0; not read here */
};

struct UiSceneEntry {
    /* 000 */ StringKey *key;  /* into UiSceneRes.objectKeys */
    /* 004 */ UiObject *object;  /* NULL while not loaded */
};

struct UiScissor {
    /* 000 */ UiObject base;
    /* 11c */ UiScissorDef *scissorDef;
};

struct UiScissorDef {
    /* 000 */ StringKey trackKey;
    /* 004 */ UiKeyframeTrack *track;  /* set by the constructor */
};

struct UiStringBlock {
    /* 000 */ UiStringBlock *next;
    /* 004 */ UiStringBlock *prev;
    /* 008 */ s32 count;
    /* 00c */ struct { u32 key; const char *text; } entries[];
};

struct UiTextDef {
    /* 000 */ u32 fontKey;
    /* 004 */ u32 stringKey;
    /* 008 */ u32 trackKey;  /* same as the object key */
    /* 00c */ u32 pointerKey;  /* PNTR object, 0 = none */
    /* 010 */ u32 scissorKey;  /* SCIS object, 0 = none */
    /* 014 */ UiFont *font;
    /* 018 */ const char *text;  /* UTF-8 */
    /* 01c */ UiKeyframeTrack *track;
    /* 020 */ UiPointer *pointer;
    /* 024 */ UiScissor *scissor;  /* its rectangle is the wrap width */
    /* 028 */ u16 align;  /* UiTextAlign */
    /* 02a */ u8 wrapToScissor;
    /* 02b */ u8 fitToWidth;  /* shrink glyphs in x when the widest line is over maxWidth */
    /* 02c */ fx32 maxWidth;  /* 1.0 = screen width; most are 1600 = 100 pixels */
    /* 030 */ u32 unk_30;  /* 0 in all files, not read here */
    /* 034 */ u32 unk_34;  /* 0 in all files, not read here */
    /* 038 */ s32 layer;
    /* 03c */ fx32 pivotX;
    /* 040 */ fx32 pivotY;
};

struct UiVertex {
    /* 000 */ s16 x;  /* 4.12, 1.0 = 256 pixels */
    /* 002 */ s16 y;
    /* 004 */ s16 z;
    /* 006 */ u16 pad_6;
    /* 008 */ u32 uv;  /* two 12.4 values */
    /* 00c */ u16 color;  /* BGR555 */
    /* 00e */ u16 pad_e;
};

struct Mtx_02068574 {
    s32 m[12];
};

struct Pt_02068574 {
    s32 x;
    s32 y;
};

struct Font_02068574 {
    u8 pad0[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 padc[0x14 - 0xc];
    s32 f14;
    s32 f18;
};

struct Style_02068574 {
    u8 pad0[0x38];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad3c[0x124 - 0x3c];
    Mtx_02068574 mtx;
};

struct Glyph_02068574 {
    s32 key;
    u8 pad4[2];
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    s16 ox;
    s16 adv;
    s16 oy;
    s16 f14;
};

struct Z_02068574 {
    u8 pad0[4];
    s32 f4;
};

struct Src_02068574 {
    virtual void Get(u16 **out);
};

extern "C" {
extern u16 sDrawTextUtf8[];
extern u16 sDrawTextUtf16[];
extern u8 gUiFonts[];
extern u8 gUiTextures[];
extern Z_02068574 sUiRenderState;
extern u32 gUiDevice_polygonId;
void UiDevice_BeginObject(s32 a);
s32 UiRenderer_MulColorTo5Bit(s32 c, s32 s);
void UiRenderer_BuildMatrix(Mtx_02068574 *m, Font_02068574 *f, s32 a, s32 b);
s32 FX_Mul_UiText(s32 a, s32 b);
BOOL UiRenderer_IsTranslationOnly(const Mtx_02068574 *m);
void Mtx43_Concat(Mtx_02068574 *a, Mtx_02068574 *b, const Mtx_02068574 *c);
void memset(void *p, s32 v, u32 n);
void Text_Utf8ToUtf16(u16 *dst, u16 *src);
void UiRenderer_GetClipRect(s32 a, Pt_02068574 *lo, Pt_02068574 *hi);
void UiFontList_WrapText(void *d, UiFont *f, u16 *a, u16 *b, s32 w, s32 x);
s32 UiFontList_GetTextWidth(void *d, UiFont *f, u16 *s);
fx32 FX_Div(fx32 a, fx32 b);
u32 UiRenderer_GetLineLength(u16 *s);
s32 UiFontList_GetLineWidth(void *d, UiFont *f, u16 *s);
Glyph_02068574 *UiFontList_GetGlyph(void *d, UiFont *f, u16 c);
void *UiTextureList_FindTexture(void *d, s32 key);
s32 UiFontList_GetKerning(void *d, UiFont *f, u16 a, u16 b);
void Mtx43_TransformPoint2D(Pt_02068574 *in, Mtx_02068574 *m, Pt_02068574 *out);
void UiDevice_DrawQuad(UiVertex *v, s32 alpha, s32 n, void *tex, s32 f, u16 *cnt);
void UiRenderer_DrawText(Font_02068574 *font, const Style_02068574 *style, UiTextDef *ctx, Src_02068574 *src, s32 a4, s32 a5, u16 *cnt);
}

/* packed 4.12 -> 12.4 texture coordinate pair */
#define TC(s, t) ((u16)(s16)((s) >> 8) | ((u16)(s16)((t) >> 8) << 16))
#pragma always_inline on
static inline fx32 FxMul_02068574(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetX_02068574(Pt_02068574 *v, s32 l, s32 r) { v[0].x = l; v[3].x = l; v[1].x = r; v[2].x = r; }
static inline void SetY_02068574(Pt_02068574 *v, s32 t, s32 b) { v[0].y = t; v[1].y = t; v[2].y = b; v[3].y = b; }
void UiRenderer_DrawText(Font_02068574 *font, const Style_02068574 *style, UiTextDef *ctx, Src_02068574 *src, s32 a4, s32 a5, u16 *cnt)
{
    Mtx_02068574 mtx;
    Pt_02068574 v[4];
    u32 tc[4];
    UiVertex vtx[4];
    u16 *text;
    Pt_02068574 lo;
    Pt_02068574 hi;
    s32 g;
    s32 b;
    s32 r;
    u16 color;
    s32 vofs;
    s32 y;
    s32 lastKey;
    void *tex;
    u32 n;
    u32 i;
    fx32 xs;
    bool out;
    int j;
    s32 alpha;
    BOOL xlate;
    UiFont *face;
    u16 *p;
    fx32 scale;
    fx32 x;
    const Glyph_02068574 *gl;

    UiDevice_BeginObject(ctx->layer);
    *cnt = 0;
    r = font->r;
    g = font->g;
    b = font->b;
    if (style) {
        if (style->r != 0xff)
            r = UiRenderer_MulColorTo5Bit(r, style->r);
        else
            r = r * 31 / 255;
        if (style->g != 0xff)
            g = UiRenderer_MulColorTo5Bit(font->g, style->g);
        else
            g = g * 31 / 255;
        if (style->r != 0xff)
            b = UiRenderer_MulColorTo5Bit(font->b, style->b);
        else
            b = b * 31 / 255;
        color = (u16)(r | (g << 5) | (b << 10));
        if (style->a != 0xff)
            alpha = UiRenderer_MulColorTo5Bit(font->a, style->a);
        else
            alpha = font->a * 31 / 255;
    } else {
        color = (u16)((r * 31 / 255) | ((g * 31 / 255) << 5) | ((b * 31 / 255) << 10));
        alpha = font->a * 31 / 255;
    }
    if (alpha == 0)
        return;

    UiRenderer_BuildMatrix(&mtx, font, ctx->pivotX, ctx->pivotY);
    mtx.m[0] = FX_Mul_UiText(mtx.m[0], font->f14);
    mtx.m[1] = FX_Mul_UiText(mtx.m[1], font->f14);
    mtx.m[3] = FX_Mul_UiText(mtx.m[3], font->f18);
    mtx.m[4] = FX_Mul_UiText(mtx.m[4], font->f18);
    if (style) {
        if (UiRenderer_IsTranslationOnly(&style->mtx)) {
            mtx.m[9] += style->mtx.m[9];
            mtx.m[10] += style->mtx.m[10];
        } else {
            Mtx43_Concat(&mtx, &mtx, &style->mtx);
        }
    }
    if (UiRenderer_IsTranslationOnly(&mtx))
        xlate = TRUE;
    else
        xlate = FALSE;
    face = ctx->font;
    if (xlate && mtx.m[9] > 0x100000)
        return;

    text = 0;
    {
        u16 *buf = sDrawTextUtf8;
        u16 *dst;
        memset(buf, 0, 0x400);
        dst = sDrawTextUtf16;
        memset(dst, 0, 0x800);
        if (src) {
            text = buf;
            src->Get(&text);
            Text_Utf8ToUtf16(dst, text);
        } else {
            Text_Utf8ToUtf16(dst, (u16 *)ctx->text);
        }
    }
    {
        s32 w = ctx->pivotY;
        vofs = 0x800;
        if (mtx.m[1] > 0x800)
            vofs -= 0x1000;
        y = -(w * 0xc0) >> 12;
    }
    p = sDrawTextUtf16;
    if (face != 0 && p != 0) {
        if (*p == 0)
            return;
        if (ctx->wrapToScissor) {
            UiRenderer_GetClipRect((s32)ctx->scissor, &lo, &hi);
            UiFontList_WrapText(gUiFonts, face, p, p, hi.x - lo.x, mtx.m[0]);
        }
        scale = 0x1000;
        if (ctx->fitToWidth) {
            s32 lim = ctx->maxWidth << 8;
            s32 w = UiFontList_GetTextWidth(gUiFonts, face, p) << 12;
            if (w != 0 && w >= lim)
                scale = FX_Div(lim, w);
        }
        lastKey = -1;
        tex = 0;
        while (*p != 0) {
            n = UiRenderer_GetLineLength(p);
            x = (-ctx->pivotX << 8) >> 12;
            switch (ctx->align) {
            case 1:
                x -= FxMul_02068574(scale, UiFontList_GetLineWidth(gUiFonts, face, p)) / 2;
                break;
            case 2:
                x -= FxMul_02068574(scale, UiFontList_GetLineWidth(gUiFonts, face, p));
                break;
            }
            for (i = 0; i < n; p++, i++) {
                gl = UiFontList_GetGlyph(gUiFonts, face, *p);
                if (gl == 0)
                    continue;
                if (gl->f14 != 0) {
                    if (gl->key != lastKey) {
                        tex = UiTextureList_FindTexture(gUiTextures, gl->key);
                        lastKey = gl->key;
                    }
                    if (tex == 0)
                        return;
                    xs = x;
                    if (i != 0) {
                        s32 k = UiFontList_GetKerning(gUiFonts, face, p[-1], p[0]);
                        xs = x + FxMul_02068574(k, scale);
                        x += k;
                    }
                    {
                        s32 right;
                        s32 ww;
                        s32 top;
                        s32 hh;
                        s32 left;
                        left = xs + FxMul_02068574(gl->ox, scale);
                        left <<= 12;
                        hh = gl->h << 12;
                        top = ((-gl->oy << 12) + (y << 12));
                        ww = gl->w;
                        right = FxMul_02068574(ww << 12, scale) + left;
                        out = FALSE;
                        SetY_02068574(v, top, (top + hh));
                        SetX_02068574(v, left, right);
                    }
                    if (xlate) {
                        v[0].x += mtx.m[9];
                        v[0].y += mtx.m[10];
                        v[1].x += mtx.m[9];
                        v[1].y += mtx.m[10];
                        v[2].x += mtx.m[9];
                        v[2].y += mtx.m[10];
                        v[3].x += mtx.m[9];
                        v[3].y += mtx.m[10];
                        if (v[0].x >= 0xff000 || v[1].x < 0 || v[0].y >= 0x17f000 || v[2].y < 0)
                            out = TRUE;
                    } else {
                        for (j = 0; j < 4; j++)
                            Mtx43_TransformPoint2D(&v[j], &mtx, &v[j]);
                    }
                    if (!out) {
                        u32 k;
                        tc[0] = TC((gl->u << 12) + 0x800, vofs + (gl->v << 12));
                        tc[1] = TC(((gl->u + gl->w) << 12) + 0x800, vofs + (gl->v << 12));
                        tc[2] = TC(((gl->u + gl->w) << 12) + 0x800, vofs + ((gl->v + gl->h) << 12));
                        tc[3] = TC((gl->u << 12) + 0x800, vofs + ((gl->v + gl->h) << 12));
                        for (k = 0; k < 4; k++) {
                            vtx[k].x = (v[k].x + 0x800) >> 8;
                            vtx[k].y = (v[k].y + 0x800) >> 8;
                            vtx[k].z = sUiRenderState.f4;
                            vtx[k].uv = tc[k];
                            vtx[k].color = color;
                        }
                        if (a5 && *cnt + 0x1c > 0xa8) {
                            *cnt = 0;
                            a5 = 0;
                        }
                        UiDevice_DrawQuad(vtx, alpha, 1, tex, a5, cnt);
                    }
                }
                x += FxMul_02068574(gl->adv, scale);
            }
            if (*p != 0)
                p++;
            y += face->lineHeight;
        }
    }
    gUiDevice_polygonId = (gUiDevice_polygonId + 1) & 0x3f;
}
