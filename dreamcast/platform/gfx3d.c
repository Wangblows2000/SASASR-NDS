/* Geometry engine: command decoding, matrices, lighting. Commands arrive from three sources and
 * all end in ge_exec(): single port writes (dc_ge_write), packed command words (ge_run), and the
 * compiled display lists of gfx3d_dl.c.
 *
 * Matrices are kept as floats in the layout of the DS (row vectors), which is also the layout the
 * SH-4 matrix unit expects. */
#include "gfx3d.h"
#include <string.h>

GeState ge __attribute__((aligned(32)));

/* Each stack level holds a position and a direction matrix. */
static Mat4 sPosStack[32], sVecStack[32];
static Mat4 sProjStack, sTexStack;

static struct {
    float dir[4][4];        /* view space light vectors */
    float obj[4][4];        /* the same in the space of the normals */
    float half[4][4];       /* half vectors for the highlight, space of the normals */
    float color[4][3];      /* 0..1 */
    float amb[4], dif[4], spe[4], emi[4];   /* 0..255 */
    bool use_table, has_specular;
    u8 shininess[128];
} sLight;

#define FX (1.0f / 4096.0f)

const u8 ge_param_count[256] = {
    [0x10] = 1, [0x12] = 1, [0x13] = 1, [0x14] = 1, [0x16] = 16, [0x17] = 12, [0x18] = 16,
    [0x19] = 12, [0x1a] = 9, [0x1b] = 3, [0x1c] = 3,
    [0x20] = 1, [0x21] = 1, [0x22] = 1, [0x23] = 2, [0x24] = 1, [0x25] = 1, [0x26] = 1, [0x27] = 1,
    [0x28] = 1, [0x29] = 1, [0x2a] = 1, [0x2b] = 1,
    [0x30] = 1, [0x31] = 1, [0x32] = 1, [0x33] = 1, [0x34] = 32,
    [0x40] = 1, [0x50] = 1, [0x60] = 1, [0x70] = 3, [0x71] = 2, [0x72] = 1,
};

/* --- matrices ------------------------------------------------------------------------------------ */

static inline void mtx_copy(Mat4 d, Mat4 s) {
    memcpy(d, s, sizeof(Mat4));
}

static void mtx_identity(Mat4 d) {
    memset(d, 0, sizeof(Mat4));
    d[0][0] = d[1][1] = d[2][2] = d[3][3] = 1.0f;
}

/* d = a * b: a is applied to a vector first. */
static void mtx_mul(Mat4 d, Mat4 a, Mat4 b) {
    mat_load((const matrix_t *)b);
    mat_apply((const matrix_t *)a);
    mat_store((matrix_t *)d);
}

/* Reads a matrix parameter block with 4x4, 4x3 or 3x3 values. */
static void mtx_read(Mat4 d, const u32 *p, u32 rows, u32 cols) {
    const s32 *s = (const s32 *)p;
    mtx_identity(d);
    for (u32 r = 0; r < rows; r++)
        for (u32 c = 0; c < cols; c++) d[r][c] = (float)*s++ * FX;
}

static void touch_pos(void) { ge.clip_dirty = true; }
static void touch_vec(void) { ge.light_dirty = true; }

static void mtx_changed(void) {
    switch (ge.mode) {
    case 0: ge.view_dirty = ge.clip_dirty = true; break;
    case 1: touch_pos(); break;
    case 2: touch_pos(); touch_vec(); break;
    case 3: ge.uv_dirty = true; break;
    }
}

static void mtx_load(Mat4 m) {
    switch (ge.mode) {
    case 0: mtx_copy(ge.proj, m); break;
    case 1: mtx_copy(ge.pos, m); break;
    case 2: mtx_copy(ge.pos, m); mtx_copy(ge.vec, m); break;
    case 3: mtx_copy(ge.tex, m); break;
    }
    mtx_changed();
}

static void mtx_mult(Mat4 m) {
    switch (ge.mode) {
    case 0: mtx_mul(ge.proj, m, ge.proj); break;
    case 1: mtx_mul(ge.pos, m, ge.pos); break;
    case 2: mtx_mul(ge.pos, m, ge.pos); mtx_mul(ge.vec, m, ge.vec); break;
    case 3: mtx_mul(ge.tex, m, ge.tex); break;
    }
    mtx_changed();
    ge.clip_dirty = true;       /* XMTRX was used */
}

static void row_scale(Mat4 m, const float s[3]) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++) m[r][c] *= s[r];
}

static void row_translate(Mat4 m, const float t[3]) {
    for (int c = 0; c < 4; c++) m[3][c] += t[0] * m[0][c] + t[1] * m[1][c] + t[2] * m[2][c];
}

static Mat4 *current_matrix(void) {
    return ge.mode == 0 ? &ge.proj : ge.mode == 3 ? &ge.tex : &ge.pos;
}

static void mtx_store(u32 i) {
    if (ge.mode == 0) mtx_copy(sProjStack, ge.proj);
    else if (ge.mode == 3) mtx_copy(sTexStack, ge.tex);
    else {
        mtx_copy(sPosStack[i], ge.pos);
        mtx_copy(sVecStack[i], ge.vec);
    }
}

static void mtx_restore(u32 i) {
    if (ge.mode == 0) mtx_copy(ge.proj, sProjStack);
    else if (ge.mode == 3) mtx_copy(ge.tex, sTexStack);
    else {
        mtx_copy(ge.pos, sPosStack[i]);
        mtx_copy(ge.vec, sVecStack[i]);
        touch_vec();
    }
    mtx_changed();
}

static void mtx_push(void) {
    mtx_store(ge.pos_sp & 31);
    if (ge.mode == 1 || ge.mode == 2) ge.pos_sp = (ge.pos_sp + 1) & 31;
    else if (ge.mode == 0) ge.proj_sp = 1;
}

static void mtx_pop(s32 n) {
    if (ge.mode == 1 || ge.mode == 2) ge.pos_sp = (ge.pos_sp - n) & 31;
    else if (ge.mode == 0) ge.proj_sp = 0;
    mtx_restore(ge.pos_sp);
}

/* --- viewport ------------------------------------------------------------------------------------- */

static void update_view(void) {
    static Mat4 port;
    float sx = ge.out_w * (1.0f / 256.0f), sy = ge.out_h * (1.0f / 192.0f);
    float l = ge.out_x + ge.vp[0] * sx, r = ge.out_x + (ge.vp[2] + 1) * sx;
    float t = ge.out_y + (191 - ge.vp[3]) * sy, b = ge.out_y + (192 - ge.vp[1]) * sy;
    const float far = 2048.0f;

    /* Columns are the outputs of ge_ftrv: x, y, w, z + w. */
    memset(port, 0, sizeof port);
    port[0][0] = (r - l) * 0.5f;
    port[1][1] = (t - b) * 0.5f;
    port[2][3] = 1.0f;
    port[3][0] = (l + r) * 0.5f;
    port[3][1] = (t + b) * 0.5f;
    port[3][2] = 1.0f;
    port[3][3] = 1.0f;
    mtx_mul(ge.view, ge.proj, port);

    ge.lim[0] = l; ge.lim[1] = r; ge.lim[2] = t; ge.lim[3] = b;
    /* The hardware clips at the edge of the picture; only inner edges need geometric clipping. */
    ge.cut[0] = l > 0.5f ? l : l - far;
    ge.cut[1] = r < 639.5f ? r : r + far;
    ge.cut[2] = t > 0.5f ? t : t - far;
    ge.cut[3] = b < 479.5f ? b : b + far;
    ge.view_dirty = false;
}

void ge_update_clip(void) {
    static Mat4 m;
    if (ge.view_dirty) update_view();
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++) m[r][c] = ge.pos[r][c] * FX;
    for (int c = 0; c < 4; c++) m[3][c] = ge.pos[3][c];
    mtx_mul(ge.clip, m, ge.view);
    ge.clip_dirty = false;
}

void gfx3d_set_viewport(float x, float y, float w, float h) {
    ge.out_x = x; ge.out_y = y; ge.out_w = w; ge.out_h = h;
    ge.view_dirty = ge.clip_dirty = true;
}

/* --- lighting ------------------------------------------------------------------------------------- */

static inline float sext10(u32 v) { return (float)((s32)(v << 22) >> 22) * (1.0f / 512.0f); }

static inline u32 rgb15(u32 c) {
    u32 r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
    r = r << 3 | r >> 2; g = g << 3 | g >> 2; b = b << 3 | b >> 2;
    return r << 16 | g << 8 | b;
}

static void split15(float *d, u32 c, float scale) {
    d[0] = (float)(c & 31) * scale;
    d[1] = (float)((c >> 5) & 31) * scale;
    d[2] = (float)((c >> 10) & 31) * scale;
}

/* Turns a view space vector into the space of the normals: dot(n * V, l) == dot(n, l * Vt). */
static void to_object(float d[4], const float l[3]) {
    for (int i = 0; i < 3; i++) d[i] = ge.vec[i][0] * l[0] + ge.vec[i][1] * l[1] + ge.vec[i][2] * l[2];
    d[3] = 0.0f;
}

static void update_lights(void) {
    for (int i = 0; i < 4; i++) {
        const float *l = sLight.dir[i];
        float h[3] = { l[0] * 0.5f, l[1] * 0.5f, (l[2] - 1.0f) * 0.5f };
        to_object(sLight.obj[i], l);
        to_object(sLight.half[i], h);
    }
    ge.light_dirty = false;
}

u32 ge_light(u32 normal) {
    float x = sext10(normal), y = sext10(normal >> 10), z = sext10(normal >> 20);
    float r = sLight.emi[0], g = sLight.emi[1], b = sLight.emi[2];
    if (ge.light_dirty) update_lights();
    u32 on = ge.attr & 15;
    for (int i = 0; on; i++, on >>= 1) {
        if (!(on & 1)) continue;
        const float *o = sLight.obj[i], *c = sLight.color[i];
        float d = -fipr(x, y, z, 0.0f, o[0], o[1], o[2], 0.0f);
        if (d < 0.0f) d = 0.0f; else if (d > 1.0f) d = 1.0f;
        float lr = sLight.amb[0] + sLight.dif[0] * d;
        float lg = sLight.amb[1] + sLight.dif[1] * d;
        float lb = sLight.amb[2] + sLight.dif[2] * d;
        if (sLight.has_specular) {
            const float *h = sLight.half[i];
            float s = -fipr(x, y, z, 0.0f, h[0], h[1], h[2], 0.0f);
            s = s > 0.0f ? 2.0f * s * s - 1.0f : 0.0f;
            if (s < 0.0f) s = 0.0f; else if (s > 1.0f) s = 1.0f;
            if (sLight.use_table) s = sLight.shininess[(int)(s * 127.0f)] * (1.0f / 255.0f);
            lr += sLight.spe[0] * s; lg += sLight.spe[1] * s; lb += sLight.spe[2] * s;
        }
        r += lr * c[0]; g += lg * c[1]; b += lb * c[2];
    }
    if (r > 255.0f) r = 255.0f;
    if (g > 255.0f) g = 255.0f;
    if (b > 255.0f) b = 255.0f;
    return (u32)(int)r << 16 | (u32)(int)g << 8 | (u32)(int)b;
}

/* --- commands ------------------------------------------------------------------------------------- */

static inline void vertex(void) {
    if (ge.prim < 0) return;
    if (ge.clip_dirty) ge_load_clip();
    gfx3d_imm_vertex();
}

static inline s16 step10(s16 v, u32 d) { return (s16)(v + ((s32)(d << 22) >> 22)); }

void ge_exec(u32 op, const u32 *p) {
    static Mat4 m;
    float f[3];

    switch (op) {
    case 0x10: ge.mode = p[0] & 3; break;
    case 0x11: mtx_push(); break;
    case 0x12: mtx_pop((s32)(p[0] << 26) >> 26); break;
    case 0x13: mtx_store(p[0] & 31); break;
    case 0x14: mtx_restore(p[0] & 31); break;
    case 0x15: mtx_identity(m); mtx_load(m); break;
    case 0x16: mtx_read(m, p, 4, 4); mtx_load(m); break;
    case 0x17: mtx_read(m, p, 4, 3); mtx_load(m); break;
    case 0x18: mtx_read(m, p, 4, 4); mtx_mult(m); break;
    case 0x19: mtx_read(m, p, 4, 3); mtx_mult(m); break;
    case 0x1a: mtx_read(m, p, 3, 3); mtx_mult(m); break;
    case 0x1b:      /* scale: never applied to the direction matrix */
        for (int i = 0; i < 3; i++) f[i] = (float)(s32)p[i] * FX;
        row_scale(*current_matrix(), f);
        mtx_changed();
        break;
    case 0x1c:
        for (int i = 0; i < 3; i++) f[i] = (float)(s32)p[i] * FX;
        row_translate(*current_matrix(), f);
        if (ge.mode == 2) row_translate(ge.vec, f);
        mtx_changed();
        break;

    case 0x20: ge.color = rgb15(p[0]); break;
    case 0x21: ge.normal = p[0]; ge.color = ge_light(p[0]); break;
    case 0x22: ge.s = (s16)p[0]; ge.t = (s16)(p[0] >> 16); break;
    case 0x23: ge.vx = (s16)p[0]; ge.vy = (s16)(p[0] >> 16); ge.vz = (s16)p[1]; vertex(); break;
    case 0x24:
        ge.vx = (s16)(p[0] << 6);
        ge.vy = (s16)((p[0] >> 10) << 6);
        ge.vz = (s16)((p[0] >> 20) << 6);
        vertex();
        break;
    case 0x25: ge.vx = (s16)p[0]; ge.vy = (s16)(p[0] >> 16); vertex(); break;
    case 0x26: ge.vx = (s16)p[0]; ge.vz = (s16)(p[0] >> 16); vertex(); break;
    case 0x27: ge.vy = (s16)p[0]; ge.vz = (s16)(p[0] >> 16); vertex(); break;
    case 0x28:
        ge.vx = step10(ge.vx, p[0]);
        ge.vy = step10(ge.vy, p[0] >> 10);
        ge.vz = step10(ge.vz, p[0] >> 20);
        vertex();
        break;

    case 0x29: ge.attr_next = p[0]; break;
    case 0x2a:
        if (ge.teximage != p[0]) { ge.teximage = p[0]; ge.hdr_dirty = ge.uv_dirty = true; }
        break;
    case 0x2b:
        if (ge.pltt != (p[0] & 0x1fff)) { ge.pltt = p[0] & 0x1fff; ge.hdr_dirty = true; }
        break;

    case 0x30:
        split15(sLight.dif, p[0], 255.0f / 31.0f);
        split15(sLight.amb, p[0] >> 16, 255.0f / 31.0f);
        if (p[0] & 0x8000) ge.color = rgb15(p[0]);
        break;
    case 0x31:
        split15(sLight.spe, p[0], 255.0f / 31.0f);
        split15(sLight.emi, p[0] >> 16, 255.0f / 31.0f);
        sLight.use_table = (p[0] & 0x8000) != 0;
        sLight.has_specular = (p[0] & 0x7fff) != 0;
        break;
    case 0x32: {
        u32 i = p[0] >> 30;
        float x = sext10(p[0]), y = sext10(p[0] >> 10), z = sext10(p[0] >> 20);
        for (int c = 0; c < 3; c++) sLight.dir[i][c] = x * ge.vec[0][c] + y * ge.vec[1][c] + z * ge.vec[2][c];
        ge.light_dirty = true;
        break;
    }
    case 0x33: split15(sLight.color[p[0] >> 30], p[0], 1.0f / 31.0f); break;
    case 0x34: memcpy(sLight.shininess, p, sizeof sLight.shininess); break;

    case 0x40: gfx3d_imm_begin(p[0] & 3); break;
    case 0x41: gfx3d_imm_end(); break;
    case 0x50: R32(0x540) = 0x80000000u | (p[0] & 3); break;
    case 0x60:
        R32(0x580) = p[0];
        memcpy(ge.vp, p, 4);
        ge.view_dirty = ge.clip_dirty = true;
        break;
    case 0x70: R32(0x600) |= 2; break;      /* BOX_TEST: always reported as visible */
    default: break;                         /* NOP, POS_TEST and VEC_TEST have no user */
    }
}

void ge_run(u32 cmds, const u32 *p, const u32 *end) {
    for (;;) {
        for (; cmds; cmds >>= 8) {
            u32 op = cmds & 0xff, n = ge_param_count[op];
            if (p + n > end) return;
            if (op) ge_exec(op, p);
            p += n;
        }
        if (p >= end) return;
        cmds = *p++;
    }
}

/* Writes to the command ports 0x04000400-0x040005ff. 0x400-0x43f takes packed command words and
 * their parameters, the others one parameter of the command that belongs to the address. */
void dc_ge_write(unsigned long addr, unsigned long value) {
    static u32 fifo_cmds, fifo_n, port_op, port_n;
    static u32 fifo_p[32], port_p[32];
    u32 a = addr & 0x1ff;

    if (a >= 0x40) {
        u32 op = a >> 2;                    /* 0x440 is command 0x10, and so on */
        if (op != port_op) { port_op = op; port_n = 0; }
        port_p[port_n++] = value;
        if (port_n >= ge_param_count[op]) { port_n = 0; ge_exec(op, port_p); }
        return;
    }
    if (!fifo_cmds) {
        fifo_cmds = value;
        fifo_n = 0;
    } else {
        fifo_p[fifo_n++] = value;
        if (fifo_n < ge_param_count[fifo_cmds & 0xff]) return;
        ge_exec(fifo_cmds & 0xff, fifo_p);
        fifo_n = 0;
        fifo_cmds >>= 8;
    }
    while (fifo_cmds && !ge_param_count[fifo_cmds & 0xff]) {
        if (fifo_cmds & 0xff) ge_exec(fifo_cmds & 0xff, NULL);
        fifo_cmds >>= 8;
    }
}

/* RAM_COUNT: polygons and vertices of this frame, read by the game at the end of it. */
void ge_update_counters(void) {
    R16(0x604) = ge.poly_count > 0xffff ? 0xffff : ge.poly_count;
    R16(0x606) = ge.vtx_count > 0xffff ? 0xffff : ge.vtx_count;
}

/* --- frame ------------------------------------------------------------------------------------------ */

void gfx3d_init(void) {
    static bool done;
    if (done) return;
    done = true;
    mtx_identity(ge.pos);
    mtx_identity(ge.vec);
    mtx_identity(ge.proj);
    mtx_identity(ge.tex);
    for (int i = 0; i < 32; i++) { mtx_identity(sPosStack[i]); mtx_identity(sVecStack[i]); }
    mtx_identity(sProjStack);
    mtx_identity(sTexStack);
    ge.prim = -1;
    ge.vp[2] = 255;
    ge.vp[3] = 191;
    ge.attr_next = ge.attr = 0x001f0080;
    ge.color = 0xffffff;
    ge.uv_dirty = ge.hdr_dirty = ge.light_dirty = true;
    gfx3d_set_viewport(0, 0, 640, 480);
    gfx3d_tex_init();
}

void gfx3d_frame_begin(void) {
    ge.poly_count = ge.vtx_count = 0;
    ge.hdr_dirty = true;
    gfx3d_tex_frame_begin();
    gfx3d_draw_frame_begin();
}

void gfx3d_frame_end(void) {
    if (ge.prim >= 0) gfx3d_imm_end();
    R32(0x604) = 0;
}
