/* Test aid, linked only when gen_build.py runs with DC_TEST=1: keeps the list of everything that the
 * menus and messages draw, with its place on the picture, for ui_check.py. */
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/types.h"

#define QUADS 1500

typedef struct Quad {           /* 36 bytes, read by ui_check.py */
    u32 key, root;              /* object and its outermost parent */
    s16 layer;
    u8 kind;                    /* 0 quad, 1 recorded text */
    u8 list;                    /* 0 lower, 1 upper screen; +2 merged */
    s16 in[4];                  /* DS pixels * 16 as the game wants it: x0, y0, x1, y1 */
    s16 out[4];                 /* pixels of the picture * 8 */
    u32 uv[2];                  /* first corner, opposite corner */
} Quad;

typedef struct Frame { s32 count; Quad quad[QUADS]; } Frame;

Frame dc_ui_trace[2] __attribute__((aligned(32)));
s32 dc_ui_trace_done;           /* index of the finished frame */

static struct { float x, y, w, h; } sView;
static u32 sKey, sRoot;
static u8 sList;

void __real_gfx3d_set_viewport(float x, float y, float w, float h);
void __wrap_gfx3d_set_viewport(float x, float y, float w, float h) {
    sView.x = x; sView.y = y; sView.w = w; sView.h = h;
    __real_gfx3d_set_viewport(x, y, w, h);
}

void __real_dc_ui_object(const UiObject *object);
void __wrap_dc_ui_object(const UiObject *object) {
    const UiObject *o = object;
    sKey = o->mapNode.key;
    while (o->parent != NULL) o = (const UiObject *)o->parent;
    sRoot = o->mapNode.key;
    __real_dc_ui_object(object);
}

int __real_dc_ui_first_list(void);
int __wrap_dc_ui_first_list(void) {
    dc_ui_trace_done ^= 1;
    dc_ui_trace[dc_ui_trace_done ^ 1].count = 0;
    return __real_dc_ui_first_list();
}

void __real_dc_ui_begin(int list, int merged);
void __wrap_dc_ui_begin(int list, int merged) {
    sList = (u8)(list | (merged ? 2 : 0));
    __real_dc_ui_begin(list, merged);
}

static void grow(s16 *b, s16 x, s16 y) {
    if (x < b[0]) b[0] = x;
    if (y < b[1]) b[1] = y;
    if (x > b[2]) b[2] = x;
    if (y > b[3]) b[3] = y;
}

static void keep(const s16 *in, const s16 *out, int kind, u32 uv0, u32 uv1) {
    Frame *f = &dc_ui_trace[dc_ui_trace_done ^ 1];
    Quad *q;
    if (f->count >= QUADS) return;
    q = &f->quad[f->count++];
    q->key = sKey; q->root = sRoot;
    q->layer = (s16)sUiRenderState.currentLayer;
    q->kind = (u8)kind; q->list = sList;
    __builtin_memcpy(q->in, in, 8);
    q->out[0] = (s16)((sView.x + out[0] * sView.w / 4096.0f) * 8.0f);
    q->out[1] = (s16)((sView.y + out[1] * sView.h / 3072.0f) * 8.0f);
    q->out[2] = (s16)((sView.x + out[2] * sView.w / 4096.0f) * 8.0f);
    q->out[3] = (s16)((sView.y + out[3] * sView.h / 3072.0f) * 8.0f);
    q->uv[0] = uv0; q->uv[1] = uv1;
}

UnkStruct_020691d8 *__real_dc_ui_place(UnkStruct_020691d8 *v, UnkStruct_020691d8 *tmp);
UnkStruct_020691d8 *__wrap_dc_ui_place(UnkStruct_020691d8 *v, UnkStruct_020691d8 *tmp) {
    s16 in[4] = { 0x7fff, 0x7fff, -0x8000, -0x8000 }, out[4] = { 0x7fff, 0x7fff, -0x8000, -0x8000 };
    UnkStruct_020691d8 *r;
    int i;
    for (i = 0; i < 4; i++) grow(in, (s16)v[i].x, (s16)v[i].y);
    r = __real_dc_ui_place(v, tmp);
    if (r == NULL) return r;
    for (i = 0; i < 4; i++) grow(out, (s16)r[i].x, (s16)r[i].y);
    keep(in, out, 0, r[0].tex, r[2].tex);
    return r;
}

/* Each glyph of a text. */
int __real_dc_ui_place_list(const u32 *words, u32 count);
int __wrap_dc_ui_place_list(const u32 *words, u32 count) {
    s16 b[4] = { 0x7fff, 0x7fff, -0x8000, -0x8000 };
    u32 i = 0, uv[2] = { 0, 0 };
    int r = __real_dc_ui_place_list(words, count);
    if (!r) return r;
    while (i < count) {
        u32 op = words[i++];
        if (op == 0x22) { if (b[0] == 0x7fff) uv[0] = words[i]; uv[1] = words[i]; }
        if (op == 0x23 || op == 0x25) grow(b, (s16)words[i], (s16)(words[i] >> 16));
        if (op == 0x41 && b[0] != 0x7fff) {
            keep(b, b, 1, uv[0], uv[1]);
            b[0] = b[1] = 0x7fff;
            b[2] = b[3] = -0x8000;
        }
        i += op == 0x23 ? 2 : op == 0x41 ? 0 : 1;
    }
    return r;
}
