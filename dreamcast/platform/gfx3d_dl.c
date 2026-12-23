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

/* Program words: operation in the top 4 bits, argument below. */
enum { P_CMD = 1, P_STRIP, P_BEGIN, P_VERTS, P_END, P_BATCH, P_MIX_BEGIN, P_MIX_VERTS, P_MIX_END,
       P_TEXTURE, P_PALETTE, P_ATTR, P_RESTORE, P_SKIN };
#define OP(o, a) ((u32)(o) << 28 | (a))
/* P_CMD argument: command << 20 | word offset of its parameters. P_STRIP is only used while compiling:
 * strips in a row become a P_BATCH, which is followed by a DlBatch and its colour words. P_TEXTURE to
 * P_RESTORE are the frequent commands, with only the word offset. P_SKIN replaces a series of P_MIX_*
 * and is followed by a DlSkin; its argument is the size of that. */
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
    u32 col_cmd;            /* P_CMD word that sets the same colour, 0 for DLV_KEEP */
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
            *c->op++ = OP(P_STRIP, MAX_STRIP);
        }
        *c->op++ = OP(P_STRIP, n);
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
    c->col_cmd = OP(P_CMD, op << 20 | offset);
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
    *c->op++ = OP(P_BEGIN, type);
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
            *c->op++ = OP(P_VERTS, (u32)(c->vert - run));
            run = c->vert;
        }
        if (stop) break;
        flush_color(c);
        if (op >= 0x29 && op <= 0x2b) states = true;
        *c->op++ = OP(P_CMD, (u32)op << 20 | (u32)(p - r->base));
    }
    *c->op++ = OP(P_END, 0);
    if (states || c->vert - first > DL_GATHER_MAX) return;
    for (u32 *o = begin; o < c->op; o++) {
        u32 kind = *o >> 28, a = *o & 0x0fffffff;
        if (kind == P_BEGIN) *o = OP(P_MIX_BEGIN, a);
        else if (kind == P_VERTS) *o = OP(P_MIX_VERTS, a);
        else if (kind == P_END) *o = OP(P_MIX_END, a);
    }
}

/* Makes a batch of the strips of ops[0..n), which have DlVert.col words as colours. */
static u32 *write_batch(u32 *out, DlVert *v, const u32 *ops, u32 n) {
    DlBatch *b = (DlBatch *)(out + 1);
    u32 *tags = (u32 *)(b + 1), count = 0, special = 0;
    float lo[3] = { 1e9f, 1e9f, 1e9f }, hi[3] = { -1e9f, -1e9f, -1e9f };

    for (u32 i = 0; i < n; i++) count += ops[i] & 0x0fffffff;
    *out = OP(P_BATCH, 0);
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
    while (b->lit < b->colors && tags[b->lit] & DLV_LIT) b->lit++;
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
        if (kind == P_CMD) {
            u32 cmd = a >> 20;
            if (cmd == 0x20 && !color) *op = 0;
            else if (cmd == 0x20) color = false;
            else if (cmd == 0x21 && !color && !normal) *op = 0;
            else if (cmd == 0x21) color = normal = false;
            continue;
        }
        if (kind != P_STRIP && kind != P_VERTS && kind != P_MIX_VERTS) continue;
        if (kind != P_STRIP) color = false;     /* these leave the colour of their last vertex */
        for (u32 i = 0; i < a; i++) {
            v--;
            if (v->col & DLV_LIT) normal = false;
            else normal = true;
            if (!(v->col & DLV_LIT) && v->col & DLV_KEEP) color = true;
            else if (kind != P_STRIP) color = false;
        }
    }
    u32 *out = ops;
    for (u32 *op = ops; op < end; op++) if (*op) *out++ = *op;
    return out;
}

/* Turns the primitives with matrix changes that begin at *op into one DlSkin when nothing else changes
 * between their vertices. Moves *op and *verts on. Returns the end of the output, NULL if not possible. */
static u32 *write_skin(u32 *out, const u32 **op, const u32 *end, DlVert **verts, const u32 *dl) {
    static struct { u16 group, place; } where[DL_GATHER_MAX];
    static u8 strip_size[DL_GATHER_MAX];
    DlGroup group[33];              /* the matrix at the beginning and 32 levels */
    DlSkin s = { 0, 1, 0, DL_NONE, 0 };
    DlVert *v = *verts, *sorted;
    u32 cur = 0;
    const u32 *o = *op;

    group[0] = (DlGroup){ DL_NONE, 0, 1 };
    for (;;) {
        /* One primitive, perhaps with matrix changes before it. */
        u32 n = s.n, first = n, groups = s.groups, now = cur, last = s.last_restore, type;
        const u32 *p = o;
        #define RESTORE() do { \
            last = *p++ & 0xfffff; \
            for (now = 1; now < groups && (dl[group[now].restore] ^ dl[last]) & 31; now++) {} \
            if (now == groups) group[groups++] = (DlGroup){ last, 0, 1 }; } while (0)
        while (p < end && *p >> 20 == (P_CMD << 8 | 0x14)) RESTORE();
        if (p >= end || *p >> 28 != P_MIX_BEGIN) break;
        type = *p++ & 3;
        for (; p < end && *p >> 28 != P_MIX_END; ) {
            if (*p >> 20 == (P_CMD << 8 | 0x14)) { RESTORE(); continue; }
            if (*p >> 28 != P_MIX_VERTS) break;
            u32 k = *p++ & 0x0fffffff;
            if (n + k > DL_GATHER_MAX) break;
            for (; k; k--, n++) {
                where[n].group = (u16)now;
                where[n].place = (u16)n;
                if (v[n].col & DLV_KEEP && !(v[n].col & DLV_LIT)) { k = 0; p = end; break; }
            }
        }
        #undef RESTORE
        if (p >= end || *p >> 28 != P_MIX_END) break;
        u32 count = n - first, corners = type == 0 ? 3 : type == 1 ? 4 : count, strips = s.strips;
        if (type == 3) corners &= ~1u;
        if (corners < 3 || count % corners) break;
        for (u32 i = first; i < n; i += corners) {
            strip_size[strips++] = (u8)corners;
            if (type == 1) { where[i + 2].place = (u16)(i + 3); where[i + 3].place = (u16)(i + 2); }
        }
        s.n = n; s.strips = strips; s.groups = groups; s.last_restore = last;
        cur = now;
        o = p + 1;
    }
    if (!s.strips || !(sorted = malloc(s.n * sizeof *sorted))) return NULL;

    for (u32 i = 0; i < s.n; i++) {
        DlGroup *g = &group[where[i].group];
        g->n++;
        if (v[i].col & DLV_LIT) s.last_normal = v[i].col;
        else g->lit = 0;
    }
    u32 *w = out + 1 + sizeof s / 4, *tags, used = 0, k = 0;
    for (u32 i = 0; i < s.groups; i++) if (group[i].n) used++;
    tags = w + used * (sizeof *group / 4) + s.strips;
    for (u32 i = 0; i < s.groups; i++) {
        if (!group[i].n) continue;
        memcpy(w, &group[i], sizeof *group);
        w += sizeof *group / 4;
        for (u32 j = 0; j < s.n; j++) {
            if (where[j].group != i) continue;
            sorted[k] = v[j];
            sorted[k].col = where[j].place * 32u;
            tags[k++] = v[j].col;
        }
    }
    for (u32 i = 0; i < s.strips; i++) *w++ = strip_size[i];
    s.groups = used;
    memcpy(out + 1, &s, sizeof s);
    *out = OP(P_SKIN, (u32)(tags + s.n - out) - 1);
    memcpy(v, sorted, s.n * sizeof *v);
    free(sorted);
    *verts = v + s.n;
    *op = o;
    return tags + s.n;
}

/* Copies the operations, joining strips and skins. Returns the end of the output. */
static u32 *join_strips(u32 *out, const u32 *op, const u32 *end, DlVert *v, const u32 *dl) {
    while (op < end) {
        u32 kind = *op >> 28, count = 0, n = 0;
        if (kind == P_MIX_BEGIN) {
            u32 *next = write_skin(out, &op, end, &v, dl);
            if (next) { out = next; continue; }
        }
        if (kind != P_STRIP) {
            u32 a = *op++ & 0x0fffffff, cmd = kind == P_CMD ? a >> 20 : 0;
            if (kind == P_VERTS || kind == P_MIX_VERTS) v += a;
            kind = cmd == 0x2a ? P_TEXTURE : cmd == 0x2b ? P_PALETTE : cmd == 0x29 ? P_ATTR
                 : cmd == 0x14 ? P_RESTORE : kind;
            *out++ = OP(kind, kind >= P_TEXTURE ? a & 0xfffff : a);
            continue;
        }
        while (op + n < end && op[n] >> 28 == P_STRIP && (!n || count + (op[n] & 0x0fffffff) <= BATCH_VERTS))
            count += op[n++] & 0x0fffffff;
        out = write_batch(out, v, op, n);
        op += n;
        v += count;
    }
    return out;
}

static void free_program(Program *g) {
    sBytes -= g->bytes;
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
            *c.op++ = OP(P_CMD, (u32)op << 20 | (u32)(p - dl));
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
     * skin needs six words, three for each matrix, one per strip and one per vertex. */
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
    return g;
}

/* --- execution --------------------------------------------------------------------------------------- */

static bool unchanged(const Program *g) {
    for (u32 i = 0; i < PROBES; i++)
        if (g->dl[g->probe[i]] != g->probe_value[i]) return false;
    return true;
}

static void execute(const Program *g) {
    const u32 *op = g->ops, *end = op + g->op_count, *dl = g->dl;
    const DlVert *v = g->verts;

    for (; op < end; op++) {
        __builtin_prefetch(op + 8);
        u32 a = *op & 0x0fffffff;
        switch (*op >> 28) {
        case P_CMD: ge_exec(a >> 20, dl + (a & 0xfffff)); break;
        case P_TEXTURE:
            if (ge.teximage != dl[a]) { ge.teximage = dl[a]; ge.hdr_dirty = ge.uv_dirty = true; }
            break;
        case P_PALETTE:
            if (ge.pltt != (dl[a] & 0x1fff)) { ge.pltt = dl[a] & 0x1fff; ge.hdr_dirty = true; }
            break;
        case P_ATTR: ge.attr_next = dl[a]; break;
        case P_RESTORE: ge_restore(dl[a] & 31); break;
        case P_BATCH: {
            const DlBatch *b = (const DlBatch *)(op + 1);
            gfx3d_batch(b, v);
            v += b->n;
            op += sizeof *b / 4 + b->colors;
            break;
        }
        case P_SKIN: {
            const DlSkin *s = (const DlSkin *)(op + 1);
            gfx3d_skin(s, v, dl);
            v += s->n;
            op += a;
            break;
        }
        case P_BEGIN: gfx3d_imm_begin(a); break;
        case P_VERTS: gfx3d_imm_verts(v, a); v += a; break;
        case P_END: gfx3d_imm_end(); break;
        case P_MIX_BEGIN: gfx3d_mixed_begin(a); break;
        case P_MIX_VERTS: gfx3d_mixed_verts(v, a); v += a; break;
        case P_MIX_END: gfx3d_mixed_end(); break;
        }
    }
    if (g->sets_st) { ge.s = g->s; ge.t = g->t; }
    if (g->sets_pos) { ge.vx = g->x; ge.vy = g->y; ge.vz = g->z; }
    ge_update_counters();
}

void gfx3d_dl_call(const u32 *dl, u32 size) {
    if (size < 4) return;
    if (size < MIN_SIZE) {
        ge_run(dl[0], dl + 1, dl + size / 4);
        return;
    }
    if (!dc_frame_open) dc_frame_begin();
    Program **head = &sTable[bucket(dl)];
    for (Program **p = head; *p; p = &(*p)->next) {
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
    trim(g->bytes);
    sBytes += g->bytes;
    g->last_used = dc_frame_number;
    g->next = *head;
    *head = g;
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
