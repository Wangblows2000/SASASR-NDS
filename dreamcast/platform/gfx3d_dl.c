/* Compiled display lists.
 *
 * A model's display list is a mix of state that the game patches in memory every frame (node
 * matrices, texture parameters, polygon attributes, materials) and vertex data that never changes.
 * The first draw turns a list into a short program: state commands stay references to words of the
 * original list and are read again at every draw, vertices become float triangle strips.
 * Primitives with matrix changes between their vertices (skinned models) keep their order and go
 * through the immediate pipeline, still with prepared vertices.
 *
 * Programs are found by address and size. Some of the vertex words are compared at every draw to
 * notice that the memory now holds another list. */
#include "gfx3d.h"
#include <stdlib.h>
#include <string.h>

#define MIN_SIZE 0x200              /* bytes; shorter lists are interpreted */
#define BUDGET (2560u * 1024)       /* bytes of compiled lists kept */
#define BUCKETS 128
#define PROBES 16

#define OP(o, a) ((u32)(o) << 28 | (a))
#define MAX_STRIP 128               /* vertices; even */
#define BATCH_VERTS 64              /* no strip is added to a batch with more vertices */

typedef struct Program {
    struct Program *next;
    const u32 *dl;
    u32 size;               /* bytes */
    u32 bytes;              /* memory used */
    u32 last_used;
    u32 op_count;
    u32 *ops;
    DlVert *verts;
    u32 probe[PROBES];      /* word offsets */
    u32 probe_value[PROBES];
    s16 s, t, x, y, z;      /* registers after the list */
    bool sets_st, sets_pos;
    struct GfxLinked *linked;       /* for the fast way, or NULL */
} Program;

static Program *sTable[BUCKETS];
static u32 sBytes;

static inline u32 bucket(const u32 *dl) { return ((u32)(uintptr_t)dl >> 5 ^ (u32)(uintptr_t)dl >> 13) & (BUCKETS - 1); }

/* --- compiler -------------------------------------------------------------------------------------- */

typedef struct {
    u32 *op;
    DlVert *vert;           /* end of the vertices written so far */
    DlVert *strip;          /* start of the open strip, NULL when none */
    u32 col;                /* tag for the next vertex */
    u32 col_cmd;            /* DP_CMD word that sets the same colour, 0 for DLV_KEEP */
    s16 s, t, x, y, z;
    bool sets_st, sets_pos;
} Compiler;

static inline bool is_vertex(u32 op) { return op >= 0x23 && op <= 0x28; }
static inline bool in_primitive(u32 op) { return op == 0 || (op >= 0x20 && op <= 0x28); }

static void close_strip(Compiler *c) {
    if (c->strip) {
        u32 n = (u32)(c->vert - c->strip);
        /* Long strips are cut; the last two vertices of a part are repeated in the next one. */
        for (; n > MAX_STRIP; n -= MAX_STRIP - 2) {
            DlVert *cut = c->vert - n + MAX_STRIP - 2;
            memmove(cut + 2, cut, (u32)(c->vert - cut) * sizeof *cut);
            c->vert += 2;
            *c->op++ = OP(DP_STRIP, MAX_STRIP);
        }
        *c->op++ = OP(DP_STRIP, n);
    }
    c->strip = NULL;
}

static inline bool same(const DlVert *a, const DlVert *b) {
    return a->x == b->x && a->y == b->y && a->z == b->z && a->s == b->s && a->t == b->t && a->col == b->col;
}

/* Adds a polygon of 3 or 4 corners. It continues the open strip when that ends in one of its edges
 * with the right winding, otherwise a new strip starts. */
static void add_polygon(Compiler *c, const DlVert *p, u32 n) {
    if (c->strip) {
        /* The next triangle of a strip is (a, b, new) or, at odd places, (b, a, new). */
        const DlVert *a = c->vert - 2, *b = c->vert - 1;
        if ((c->vert - c->strip) & 1) { const DlVert *t = a; a = b; b = t; }
        for (u32 i = 0; i < n; i++) {
            if (!same(&p[i], a) || !same(&p[(i + 1) % n], b)) continue;
            if (n == 3) {
                *c->vert++ = p[(i + 2) % n];
                return;
            }
            /* First the corner next to the older of the two shared vertices. */
            u32 odd = (c->vert - c->strip) & 1;
            *c->vert++ = p[(i + (odd ? 2 : 3)) % 4];
            *c->vert++ = p[(i + (odd ? 3 : 2)) % 4];
            return;
        }
    }
    close_strip(c);
    c->strip = c->vert;
    *c->vert++ = p[0];
    *c->vert++ = p[1];
    if (n == 4) *c->vert++ = p[3];
    *c->vert++ = p[2];
}

/* Makes the current colour of the geometry engine match the compiler's, before anything that may
 * depend on it or change how it is computed. */
static void flush_color(Compiler *c) {
    if (c->col_cmd) *c->op++ = c->col_cmd;
    c->col_cmd = 0;
    c->col = DLV_KEEP;
}

static void read_vertex(Compiler *c, u32 op, const u32 *p) {
    switch (op) {
    case 0x23: c->x = (s16)p[0]; c->y = (s16)(p[0] >> 16); c->z = (s16)p[1]; break;
    case 0x24:
        c->x = (s16)(p[0] << 6);
        c->y = (s16)((p[0] >> 10) << 6);
        c->z = (s16)((p[0] >> 20) << 6);
        break;
    case 0x25: c->x = (s16)p[0]; c->y = (s16)(p[0] >> 16); break;
    case 0x26: c->x = (s16)p[0]; c->z = (s16)(p[0] >> 16); break;
    case 0x27: c->y = (s16)p[0]; c->z = (s16)(p[0] >> 16); break;
    case 0x28:
        c->x += (s16)((s32)(p[0] << 22) >> 22);
        c->y += (s16)((s32)(p[0] << 12) >> 22);
        c->z += (s16)((s32)(p[0] << 2) >> 22);
        break;
    }
    c->sets_pos = true;
}

/* Colour, normal and texture coordinate commands. */
static void read_attribute(Compiler *c, u32 op, const u32 *p, u32 offset) {
    if (op == 0x22) {
        c->s = (s16)p[0];
        c->t = (s16)(p[0] >> 16);
        c->sets_st = true;
        return;
    }
    if (op == 0x20) {
        u32 r = p[0] & 31, g = p[0] >> 5 & 31, b = p[0] >> 10 & 31;
        c->col = (r << 3 | r >> 2) << 16 | (g << 3 | g >> 2) << 8 | (b << 3 | b >> 2);
    } else {
        c->col = DLV_LIT | (p[0] & 0x3fffffff);
    }
    c->col_cmd = OP(DP_CMD, op << 20 | offset);
}

static inline DlVert make_vertex(const Compiler *c) {
    return (DlVert){ c->x, c->y, c->z, c->s, c->t, c->col };
}

/* A reader for packed command words. */
typedef struct { const u32 *base, *p, *end; u32 cmds; } Reader;

/* Next command, or -1 at the end. Its parameters are at *param. */
static s32 next_command(Reader *r, const u32 **param) {
    while (!r->cmds) {
        if (r->p >= r->end) return -1;
        r->cmds = *r->p++;
    }
    u32 op = r->cmds & 0xff, n = ge_param_count[op];
    if (n > (u32)(r->end - r->p)) return -1;
    r->cmds >>= 8;
    *param = r->p;
    r->p += n;
    return (s32)op;
}

/* True when nothing but vertex data comes before the end of the primitive. */
static bool is_static_primitive(Reader r) {
    const u32 *p;
    for (;;) {
        s32 op = next_command(&r, &p);
        if (op < 0 || op == 0x41 || op == 0x40) return true;
        if (!in_primitive((u32)op)) return false;
    }
}

static void compile_static(Compiler *c, Reader *r, u32 type) {
    DlVert poly[4];
    const u32 *p;
    u32 n = 0, corners = type == 0 ? 3 : 4;
    /* Lone vertices of strips with less than three are taken back. */
    DlVert *first = c->vert;

    if (type >= 2) { close_strip(c); first = c->vert; c->strip = first; }
    for (;;) {
        Reader before = *r;
        s32 op = next_command(r, &p);
        if (op < 0 || op == 0x41) break;
        if (op == 0x40) { *r = before; break; }     /* END is optional */
        if (op == 0) continue;
        if (!is_vertex((u32)op)) { read_attribute(c, (u32)op, p, (u32)(p - r->base)); continue; }
        read_vertex(c, (u32)op, p);
        if (type >= 2) {
            *c->vert++ = make_vertex(c);
        } else {
            poly[n++] = make_vertex(c);
            if (n == corners) { add_polygon(c, poly, n); n = 0; }
        }
    }
    if (type >= 2) {
        u32 count = (u32)(c->vert - first);
        if (type == 3) count &= ~1u;
        if (count < 3) { c->vert = first; c->strip = NULL; return; }
        c->vert = first + count;
        close_strip(c);
    }
}

static void compile_mixed(Compiler *c, Reader *r, u32 type) {
    const u32 *p;
    close_strip(c);
    DlVert *run = c->vert, *first = run;
    u32 *begin = c->op;
    bool states = false;        /* the header may change inside of the primitive */
    *c->op++ = OP(DP_BEGIN, type);
    for (;;) {
        Reader before = *r;
        s32 op = next_command(r, &p);
        bool stop = op < 0 || op == 0x41 || op == 0x40;
        if (op == 0x40) *r = before;
        if (op == 0) continue;
        if (!stop && is_vertex((u32)op)) {
            read_vertex(c, (u32)op, p);
            *c->vert++ = make_vertex(c);
            continue;
        }
        if (!stop && in_primitive((u32)op)) { read_attribute(c, (u32)op, p, (u32)(p - r->base)); continue; }
        if (c->vert != run) {
            /* After a run the engine holds the colour of its last vertex. */
            if (c->vert[-1].col == c->col) { c->col = DLV_KEEP; c->col_cmd = 0; }
            *c->op++ = OP(DP_VERTS, (u32)(c->vert - run));
            run = c->vert;
        }
        if (stop) break;
        flush_color(c);
        if (op >= 0x29 && op <= 0x2b) states = true;
        *c->op++ = OP(DP_CMD, (u32)op << 20 | (u32)(p - r->base));
    }
    *c->op++ = OP(DP_END, 0);
    if (states || c->vert - first > DL_GATHER_MAX) return;
    for (u32 *o = begin; o < c->op; o++) {
        u32 kind = *o >> 28, a = *o & 0x0fffffff;
        if (kind == DP_BEGIN) *o = OP(DP_MIX_BEGIN, a);
        else if (kind == DP_VERTS) *o = OP(DP_MIX_VERTS, a);
        else if (kind == DP_END) *o = OP(DP_MIX_END, a);
    }
}

/* Brings strips that face the same way together, so that the ones that face away from the camera are left out
 * in one piece (vtx_front). Only for polygons whose order does not matter. */
static void sort_strips(DlVert *v, u32 *ops, u32 n) {
    static float normal[BATCH_VERTS / 3 + 1][3];
    static DlVert copy[BATCH_VERTS];
    static u16 start[BATCH_VERTS / 3 + 1], length[BATCH_VERTS / 3 + 1];
    u32 count = 0;
    if (n < 3) return;
    for (u32 s = 0; s < n; s++) {
        float *m = normal[s];
        start[s] = (u16)count;
        length[s] = (u16)(ops[s] & 0x0fffffff);
        m[0] = m[1] = m[2] = 0.0f;
        for (u32 i = 2; i < length[s]; i++) {
            const DlVert *a = &v[count + i - 2], *b = a + 1, *c = a + 2;
            float e[3] = { b->x - a->x, b->y - a->y, b->z - a->z }, f[3] = { c->x - a->x, c->y - a->y, c->z - a->z };
            float k = i & 1 ? -1.0f : 1.0f;
            m[0] += k * (e[1] * f[2] - e[2] * f[1]);
            m[1] += k * (e[2] * f[0] - e[0] * f[2]);
            m[2] += k * (e[0] * f[1] - e[1] * f[0]);
        }
        float l = m[0] * m[0] + m[1] * m[1] + m[2] * m[2];
        l = l > 0.0f ? frsqrt(l) : 0.0f;
        m[0] *= l; m[1] *= l; m[2] *= l;
        count += length[s];
    }
    memcpy(copy, v, count * sizeof *v);
    for (u32 s = 0, last = 0; s < n; s++) {     /* always the nearest direction of those that are left */
        u32 best = 0;
        float most = -4.0f;
        for (u32 i = 0; i < n; i++) {
            if (!length[i]) continue;
            float k = normal[i][0] * normal[last][0] + normal[i][1] * normal[last][1] + normal[i][2] * normal[last][2];
            if (k > most) { most = k; best = i; }
        }
        memcpy(v, &copy[start[best]], length[best] * sizeof *v);
        v += length[best];
        ops[s] = OP(DP_STRIP, length[best]);
        length[best] = 0;
        last = best;
    }
}

/* Makes a batch of the strips of ops[0..n), which have DlVert.col words as colours. */
static u32 *write_batch(u32 *out, DlVert *v, const u32 *ops, u32 n) {
    DlBatch *b = (DlBatch *)(out + 1);
    u32 *tags = (u32 *)(b + 1), count = 0, special = 0;
    float lo[3] = { 1e9f, 1e9f, 1e9f }, hi[3] = { -1e9f, -1e9f, -1e9f };

    for (u32 i = 0; i < n; i++) count += ops[i] & 0x0fffffff;
    *out = OP(DP_BATCH, 0);
    memset(b, 0, sizeof *b);
    b->n = count;
    for (u32 i = 0; i < count; i++) {
        const float p[3] = { v[i].x, v[i].y, v[i].z };
        for (int k = 0; k < 3; k++) {
            if (p[k] < lo[k]) lo[k] = p[k];
            if (p[k] > hi[k]) hi[k] = p[k];
        }
        special |= v[i].col & (DLV_LIT | DLV_KEEP);
    }
    for (int k = 0; k < 3; k++) {
        b->center[k] = (lo[k] + hi[k]) * 0.5f;
        b->extent[k] = (hi[k] - lo[k]) * 0.5f;
    }
    b->radius = __builtin_sqrtf(b->extent[0] * b->extent[0] + b->extent[1] * b->extent[1]
                                + b->extent[2] * b->extent[2]);
    if (special)
        for (u32 i = 0; i < count; i++) {
            u32 k = b->colors;
            while (k && tags[k - 1] != v[i].col) k--;
            if (!k) { tags[b->colors++] = v[i].col; k = b->colors; }
            v[i].col = k - 1;
        }
    /* The normals first. */
    for (u32 k = 0; k < b->colors; k++) {
        if (!(tags[k] & DLV_LIT)) continue;
        u32 to = b->lit++, tag = tags[k];
        if (k == to) continue;
        tags[k] = tags[to]; tags[to] = tag;
        for (u32 i = 0; i < count; i++) v[i].col = v[i].col == k ? to : v[i].col == to ? k : v[i].col;
    }
    for (u32 i = 0, last = 0; i < n; i++) {
        last += ops[i] & 0x0fffffff;
        v[last - 1].col |= DLV_END;
    }
    return tags + b->colors;
}

/* Removes COLOR and NORMAL commands that set a colour which nothing uses: most of them come from
 * flush_color. v: end of the vertices. Returns the new end of the operations. */
static u32 *drop_unused_colors(u32 *ops, u32 *end, const DlVert *v) {
    bool color = true, normal = true;       /* is the current one used later? */
    for (u32 *op = end; op-- > ops;) {
        u32 kind = *op >> 28, a = *op & 0x0fffffff;
        if (kind == DP_CMD) {
            u32 cmd = a >> 20;
            if (cmd == 0x20 && !color) *op = 0;
            else if (cmd == 0x20) color = false;
            else if (cmd == 0x21 && !color && !normal) *op = 0;
            else if (cmd == 0x21) color = normal = false;
            continue;
        }
        if (kind != DP_STRIP && kind != DP_VERTS && kind != DP_MIX_VERTS) continue;
        if (kind != DP_STRIP) color = false;     /* these leave the colour of their last vertex */
        for (u32 i = 0; i < a; i++) {
            v--;
            if (v->col & DLV_LIT) normal = false;
            else normal = true;
            if (!(v->col & DLV_LIT) && v->col & DLV_KEEP) color = true;
            else if (kind != DP_STRIP) color = false;
        }
    }
    u32 *out = ops;
    for (u32 *op = ops; op < end; op++) if (*op) *out++ = *op;
    return out;
}

/* Turns the primitives with matrix changes that begin at *op into one DlSkin when nothing else changes
 * between their vertices. Moves *op and *verts on. Returns the end of the output, NULL if not possible. */
static u32 *write_skin(u32 *out, u32 **op, const u32 *end, DlVert **verts, const u32 *dl) {
    static struct { u16 group, place, color; } where[DL_GATHER_MAX];     /* color: vertex or DL_LOOSE that it has the colour of */
    static u8 strip_size[DL_GATHER_MAX];
    static DlLoose loose[DL_LOOSE_MAX];
    DlGroup group[33];              /* the matrix at the beginning and 32 levels */
    DlSkin s = { 0, 1, 0, DL_NONE, 0, 0, 0 };
    DlVert *v = *verts, *sorted;
    u32 cur = 0, color = DL_NONE;
    const u32 *o = *op;

    group[0] = (DlGroup){ DL_NONE, 0, 1 };
    for (;;) {
        /* One primitive, perhaps with matrix changes and colours before it. */
        u32 n = s.n, first = n, groups = s.groups, now = cur, last = s.last_restore, type;
        u32 have = color, looses = s.loose, normal = s.last_normal;
        bool bad = false;
        const u32 *p = o;
        for (type = DL_NONE; p < end && !bad; p++) {
            u32 kind = *p >> 28, a = *p & 0x0fffffff;
            if (kind == DP_CMD && a >> 20 == 0x14) {
                last = a & 0xfffff;
                for (now = 1; now < groups && (dl[group[now].restore] ^ dl[last]) & 31; now++) {}
                if (now == groups) group[groups++] = (DlGroup){ last, 0, 1 };
            } else if (kind == DP_CMD && a >> 20 == 0x21) {
                if (looses == DL_LOOSE_MAX) { bad = true; break; }
                normal = DLV_LIT | (dl[a & 0xfffff] & 0x3fffffff);
                loose[looses] = (DlLoose){ now, normal };
                have = DL_LOOSE | looses++;
            } else if (kind == DP_MIX_BEGIN && type == DL_NONE) {
                type = a & 3;
            } else if (kind == DP_MIX_VERTS && type != DL_NONE) {
                if (n + a > DL_GATHER_MAX) { bad = true; break; }
                for (; a; a--, n++) {
                    where[n].group = (u16)now;
                    where[n].place = (u16)n;
                    if (!(v[n].col & DLV_KEEP) || v[n].col & DLV_LIT) have = n;
                    if (have == DL_NONE) bad = true;        /* the colour comes from before the first primitive */
                    where[n].color = (u16)have;
                    if (v[n].col & DLV_LIT) normal = v[n].col;
                }
            } else {
                bad = kind != DP_MIX_END || type == DL_NONE;
                break;
            }
        }
        if (bad || p >= end) break;
        u32 count = n - first, corners = type == 0 ? 3 : type == 1 ? 4 : count, strips = s.strips;
        if (type == 3) corners &= ~1u;
        if (corners < 3 || count % corners) break;
        for (u32 i = first; i < n; i += corners) {
            strip_size[strips++] = (u8)corners;
            if (type == 1) { where[i + 2].place = (u16)(i + 3); where[i + 3].place = (u16)(i + 2); }
        }
        s.n = n; s.strips = strips; s.groups = groups; s.last_restore = last; s.loose = looses; s.last_normal = normal;
        cur = now;
        color = have;
        o = p + 1;
    }
    if (!s.strips || !(sorted = malloc(s.n * sizeof *sorted))) return NULL;

    u8 number[33];                  /* of the groups that are used, in the output */
    memset(number, 0, sizeof number);
    for (u32 i = 0; i < s.loose; i++) number[loose[i].group] = 1;
    for (u32 i = 0; i < s.n; i++) {
        DlGroup *g = &group[where[i].group];
        g->n++;
        number[where[i].group] = 1;
        if (where[i].color != i || !(v[i].col & DLV_LIT)) g->lit = 0;
    }
    u32 *w = out + 1 + sizeof s / 4, *tags, used = 0, k = 0;
    for (u32 i = 0; i < s.groups; i++) if (number[i]) used++;
    tags = w + used * (sizeof *group / 4) + s.strips;
    used = 0;
    for (u32 i = 0; i < s.groups; i++) {
        if (!number[i]) continue;
        number[i] = (u8)used++;
        memcpy(w, &group[i], sizeof *group);
        w += sizeof *group / 4;
        for (u32 j = 0; j < s.n; j++) {
            if (where[j].group != i) continue;
            u32 from = where[j].color;
            sorted[k] = v[j];
            sorted[k].col = where[j].place * 32u;
            tags[k++] = from == j ? v[j].col : DLV_KEEP | (from & DL_LOOSE ? from : where[from].place);
            if (from != j) s.keeps++;
        }
    }
    for (u32 i = 0; i < s.strips; i++) *w++ = strip_size[i];
    w = tags + s.n;
    for (u32 i = 0; i < s.loose; i++) { *w++ = number[loose[i].group]; *w++ = loose[i].tag; }
    s.groups = used;
    memcpy(out + 1, &s, sizeof s);
    *out = OP(DP_SKIN, (u32)(w - out) - 1);
    memcpy(v, sorted, s.n * sizeof *v);
    free(sorted);
    *verts = v + s.n;
    *op += o - *op;
    return w;
}

/* Copies the operations, joining strips and skins. Returns the end of the output. */
static u32 *join_strips(u32 *out, u32 *op, const u32 *end, DlVert *v, const u32 *dl) {
    u32 tex = 1u << 26, attr = 0;       /* not known: as if translucent */
    while (op < end) {
        u32 kind = *op >> 28, count = 0, n = 0;
        if (kind == DP_MIX_BEGIN) {
            u32 *next = write_skin(out, &op, end, &v, dl);
            if (next) { out = next; continue; }
        }
        if (kind != DP_STRIP) {
            u32 a = *op++ & 0x0fffffff, cmd = kind == DP_CMD ? a >> 20 : 0;
            if (kind == DP_VERTS || kind == DP_MIX_VERTS) v += a;
            if (cmd == 0x2a) tex = dl[a & 0xfffff];
            if (cmd == 0x29) attr = dl[a & 0xfffff];
            kind = cmd == 0x2a ? DP_TEXTURE : cmd == 0x2b ? DP_PALETTE : cmd == 0x29 ? DP_ATTR
                 : cmd == 0x14 ? DP_RESTORE : kind;
            *out++ = OP(kind, kind >= DP_TEXTURE ? a & 0xfffff : a);
            continue;
        }
        while (op + n < end && op[n] >> 28 == DP_STRIP && (!n || count + (op[n] & 0x0fffffff) <= BATCH_VERTS))
            count += op[n++] & 0x0fffffff;
        u32 format = tex >> 26 & 7;
        if (format != 1 && format != 6 && (attr >> 16 & 31) == 31 && count <= BATCH_VERTS) sort_strips(v, op, n);
        out = write_batch(out, v, op, n);
        op += n;
        v += count;
    }
    return out;
}

static void free_program(Program *g) {
    sBytes -= g->bytes;
    free(g->linked);
    free(g->ops);
    free(g);
}

static void trim(u32 wanted) {
    while (sBytes + wanted > BUDGET) {
        Program **best = NULL;
        for (u32 i = 0; i < BUCKETS; i++)
            for (Program **p = &sTable[i]; *p; p = &(*p)->next)
                if (!best || (s32)((*p)->last_used - (*best)->last_used) < 0) best = p;
        if (!best) return;
        Program *g = *best;
        *best = g->next;
        free_program(g);
    }
}

static Program *compile(const u32 *dl, u32 size) {
    Reader start = { dl, dl, dl + size / 4, 0 }, r = start;
    const u32 *p;
    u32 commands = 0, vertices = 0;
    s32 op;

    while ((op = next_command(&r, &p)) >= 0) {
        commands++;
        if (is_vertex((u32)op)) vertices++;
    }
    if (!vertices) return NULL;

    /* A command produces at most itself, a colour flush, a closed strip and a run of vertices. */
    u32 max_ops = commands * 4 + 4;
    u32 vert_bytes = (vertices + vertices / 32 + 8) * sizeof(DlVert);   /* with room for cut strips */
    Program *g = calloc(1, sizeof *g);
    u32 *tmp = malloc(vert_bytes + max_ops * 4);
    if (!g || !tmp) { free(g); free(tmp); return NULL; }

    DlVert *verts = (DlVert *)tmp;
    u32 *ops = (u32 *)((u8 *)tmp + vert_bytes);
    Compiler c = { .op = ops, .vert = verts, .col = DLV_KEEP };
    c.s = ge.s; c.t = ge.t; c.x = ge.vx; c.y = ge.vy; c.z = ge.vz;

    r = start;
    while ((op = next_command(&r, &p)) >= 0) {
        if (op == 0 || op == 0x41) continue;
        if (op == 0x40) {
            u32 type = p[0] & 3;
            if (is_static_primitive(r)) compile_static(&c, &r, type);
            else compile_mixed(&c, &r, type);
        } else if (in_primitive((u32)op)) {
            if (is_vertex((u32)op)) read_vertex(&c, (u32)op, p);
            else read_attribute(&c, (u32)op, p, (u32)(p - dl));
        } else {
            close_strip(&c);
            flush_color(&c);
            *c.op++ = OP(DP_CMD, (u32)op << 20 | (u32)(p - dl));
        }
    }
    close_strip(&c);
    flush_color(&c);

    /* Where to look for changes: parameters of vertices spread over the list. */
    u32 step = (vertices + PROBES - 1) / PROBES, seen = 0, k = 0;
    r = start;
    while ((op = next_command(&r, &p)) >= 0 && k < PROBES)
        if (is_vertex((u32)op) && seen++ % step == 0) {
            g->probe[k] = (u32)(p - dl);
            g->probe_value[k++] = p[0];
        }
    for (; k < PROBES; k++) { g->probe[k] = g->probe[0]; g->probe_value[k] = g->probe_value[0]; }

    /* A batch adds eleven words (a strip has at least three vertices) and up to one colour per vertex. A
     * skin needs eight words, three for each matrix, one per strip and one per vertex. */
    u32 used_verts = (u32)(c.vert - verts) * sizeof(DlVert);
    c.op = drop_unused_colors(ops, c.op, c.vert);
    u32 *joined = malloc(((u32)(c.op - ops) * 2 + (u32)(c.vert - verts) * 5) * 4);
    if (!joined) { free(g); free(tmp); return NULL; }
    g->op_count = (u32)(join_strips(joined, ops, c.op, verts, dl) - joined);
    /* Final block: operations first, then the vertices. */
    g->ops = malloc(g->op_count * 4 + used_verts);
    if (!g->ops) { free(g); free(tmp); free(joined); return NULL; }
    g->verts = (DlVert *)(g->ops + g->op_count);
    memcpy(g->ops, joined, g->op_count * 4);
    free(joined);
    memcpy(g->verts, verts, used_verts);
    free(tmp);

    g->bytes = sizeof *g + g->op_count * 4 + used_verts;
    g->dl = dl;
    g->size = size;
    g->s = c.s; g->t = c.t; g->x = c.x; g->y = c.y; g->z = c.z;
    g->sets_st = c.sets_st;
    g->sets_pos = c.sets_pos;
    g->linked = gfx3d_link(g->ops, g->op_count, dl, size, g->verts);
    g->bytes += gfx3d_linked_bytes(g->linked);
    return g;
}

/* --- execution --------------------------------------------------------------------------------------- */

static bool unchanged(const Program *g) {
    for (u32 i = 0; i < PROBES; i++)
        if (g->dl[g->probe[i]] != g->probe_value[i]) return false;
    return true;
}

static void __attribute__((noinline)) execute_ops(const Program *g) {
    const u32 *op = g->ops, *end = op + g->op_count, *dl = g->dl;
    const DlVert *v = g->verts;

    for (; op < end; op++) {
        __builtin_prefetch(op + 8);
        u32 a = *op & 0x0fffffff;
        switch (*op >> 28) {
        case DP_CMD: ge_exec(a >> 20, dl + (a & 0xfffff)); break;
        case DP_TEXTURE:
            if (ge.teximage != dl[a]) { ge.teximage = dl[a]; ge.hdr_dirty = ge.uv_dirty = true; }
            break;
        case DP_PALETTE:
            if (ge.pltt != (dl[a] & 0x1fff)) { ge.pltt = dl[a] & 0x1fff; ge.hdr_dirty = true; }
            break;
        case DP_ATTR: ge.attr_next = dl[a]; break;
        case DP_RESTORE: ge_restore(dl[a] & 31); break;
        case DP_BATCH: {
            const DlBatch *b = (const DlBatch *)(op + 1);
            gfx3d_batch(b, v);
            v += b->n;
            op += sizeof *b / 4 + b->colors;
            break;
        }
        case DP_SKIN: {
            const DlSkin *s = (const DlSkin *)(op + 1);
            gfx3d_skin(s, v, dl);
            v += s->n;
            op += a;
            break;
        }
        case DP_BEGIN: gfx3d_imm_begin(a); break;
        case DP_VERTS: gfx3d_imm_verts(v, a); v += a; break;
        case DP_END: gfx3d_imm_end(); break;
        case DP_MIX_BEGIN: gfx3d_mixed_begin(a); break;
        case DP_MIX_VERTS: gfx3d_mixed_verts(v, a); v += a; break;
        case DP_MIX_END: gfx3d_mixed_end(); break;
        }
    }
    ge_update_counters();
}

static void execute(const Program *g) {
    if (!g->linked || !gfx3d_run(g->linked, g->dl)) execute_ops(g);
    if (g->sets_st) { ge.s = g->s; ge.t = g->t; }
    if (g->sets_pos) { ge.vx = g->x; ge.vy = g->y; ge.vz = g->z; }
}

static void add_program(Program *g) {
    Program **head = &sTable[bucket(g->dl)];
    trim(g->bytes);
    sBytes += g->bytes;
    g->last_used = dc_frame_number;
    g->next = *head;
    *head = g;
}

/* Makes the textures that a list names. Returns false when its vertices depend on registers that are only
 * known when it is drawn. */
static bool prepare_textures(const u32 *dl, u32 size, u32 min_video) {
    Reader r = { dl, dl, dl + size / 4, 0 };
    const u32 *p;
    u32 tex = 0, pltt = 0, attr = 0, done = 0, done_pltt = 0;
    bool has_tex = false, has_pltt = false, has_attr = false, has_st = false, has_pos = false, fixed = true;
    s32 op;
    while ((op = next_command(&r, &p)) >= 0) {
        if (op == 0x2a) { tex = p[0]; has_tex = true; }
        else if (op == 0x2b) { pltt = p[0] & 0x1fff; has_pltt = true; }
        else if (op == 0x29) { attr = p[0]; has_attr = true; }
        else if (op == 0x22) has_st = true;
        else if (is_vertex((u32)op)) {
            if (op <= 0x24) has_pos = true;
            if (!has_pos || (!has_st && (!has_tex || (tex >> 26 & 7)))) fixed = false;
        } else if (op == 0x40) {
            u32 fmt = tex >> 26 & 7;
            if (!has_tex || !fmt || (!has_pltt && fmt != 7)) continue;
            if (has_attr && (!(attr & 0x1f0000) || !(attr & 0xc0) || (attr >> 4 & 3) == 3)) continue;  /* not drawn */
            if ((tex == done && pltt == done_pltt) || pvr_mem_available() < min_video) continue;
            gfx3d_tex_get(tex, pltt << (fmt == 2 ? 3 : 4));
            done = tex; done_pltt = pltt;
        }
    }
    return fixed;
}

/* While the game loads: what a list needs when it is drawn for the first time. */
void gfx3d_dl_prepare(const u32 *dl, u32 size, u32 min_main, u32 min_video) {
    if (size < 4) return;
    bool fixed = prepare_textures(dl, size, min_video);
    if (!fixed || size < MIN_SIZE || sBytes + size * 3 > BUDGET || dc_memory_free() < min_main) return;
    for (Program *g = sTable[bucket(dl)]; g; g = g->next)
        if (g->dl == dl && g->size == size) return;     /* gfx3d_dl_call finds out whether it still fits */
    Program *g = compile(dl, size);
    if (g) add_program(g);
}

void gfx3d_dl_call(const u32 *dl, u32 size) {
    if (size < 4) return;
    if (size < MIN_SIZE) {
        ge_run(dl[0], dl + 1, dl + size / 4);
        return;
    }
    if (!dc_frame_open) dc_frame_begin();
    for (Program **p = &sTable[bucket(dl)]; *p; p = &(*p)->next) {
        Program *g = *p;
        if (g->dl != dl || g->size != size) continue;
        if (g->last_used == dc_frame_number || unchanged(g)) {      /* one look for each frame */
            g->last_used = dc_frame_number;
            execute(g);
            return;
        }
        *p = g->next;
        free_program(g);
        break;
    }
    Program *g = compile(dl, size);
    if (!g) {
        ge_run(dl[0], dl + 1, dl + size / 4);
        return;
    }
    add_program(g);
    execute(g);
}

void gfx3d_forget_range(const void *start, u32 size) {
    const u8 *lo = start, *hi = lo + size;
    for (u32 i = 0; i < BUCKETS; i++)
        for (Program **p = &sTable[i]; *p;) {
            Program *g = *p;
            const u8 *a = (const u8 *)g->dl;
            if (a < hi && a + g->size > lo) { *p = g->next; free_program(g); }
            else p = &g->next;
        }
}
