/* The fast way through a compiled display list (see gfx3d_dl.c).
 *
 * The state commands of a list form a small graph that never changes: each batch of triangles belongs to
 * one material (five words of the list and perhaps a texture matrix) and to one joint (a chain of matrix
 * parameters). Both are looked at only when a batch that uses them may be visible, and what follows from
 * them - polygon header, texture scale, light colours, the matrix from the joint to the model - is kept
 * until one of the words changes. So the second view of a split screen, and every later picture of the
 * track, only compares words, places the model and transforms vertices.
 *
 * gfx3d_link makes the graph from the operations of a Program, or gives up when it finds a command that it
 * does not know; then gfx3d_dl.c executes the operations one by one. */
#include "gfx3d.h"
#include <stdlib.h>
#include <string.h>

#define DL_FACES_MAX 192
#define NONE 0xffffu                /* no word of the list: the register is as it was before */
enum { R_TEX, R_PLTT, R_ATTR, R_DIF, R_SPE, R_COUNT };
enum { TM_LIVE, TM_IDENTITY, TM_LOAD };     /* texture matrix: as before the list, identity, word at[R_COUNT] */
#define ATTR_USED 0xc0ffffffu       /* all but the polygon ID, which the PVR does not have */

typedef struct {
    u32 val[R_COUNT];               /* the words that the rest was made from */
    u32 key;                        /* gfx3d_hdr_key() of then, 0: nothing is valid */
    GfxHdr *hdr;
    u32 alpha;
    /* --- */
    u16 at[R_COUNT + 1];            /* word offsets */
    u8 tex_mode, how;               /* TM_*; HOW_* */
    s16 light;                      /* index of the LightMat, -1 without */
    float us, vs;                   /* ge.uv[0], [4] */
    u32 tex_sum;                    /* of the words of TM_LOAD */
    float uv[4];                    /* the other numbers of ge.uv */
} __attribute__((aligned(32))) Mat;
enum { HOW_HIDDEN, HOW_SCALE, HOW_MATRIX, HOW_SPECIAL };

typedef struct {
    LightColors c;
    u32 dif, spe, color, attr;      /* made from these */
} LightMat;

typedef struct {
    Mat4 pos;                       /* from the joint to the model */
    float vec[3][4];                /* the same for normals */
    float grow;                     /* bound for the change of a length by pos */
    u16 parent, mult, scale, fill;  /* word offsets of the matrix and the scale, or NONE */
    u32 sum;                        /* of the words; 0: not valid */
} __attribute__((aligned(32))) Node;

typedef struct {
    float center[3], extent[3], radius;     /* in this order for batch_sphere and batch_box */
    const DlVert *v;
    /* --- */
    const u32 *tags;                /* DlVert.col words, NULL: the vertices hold their colours */
    u16 n, colors, lit;
    u16 mat, node;
    u8 kind, keep;                  /* DRAW_*; KEEP_*: colour of DLV_KEEP vertices */
    u32 keep_at;
    const void *src;                /* DlBatch or DlSkin */
    u32 groups;                     /* first group of a skin */
    const u16 *faces;               /* planes of the strips for vtx_front, or NULL */
} __attribute__((aligned(32))) Draw;
enum { DRAW_BATCH, DRAW_SKIN };
enum { KEEP_LIVE, KEEP_COLOR, KEEP_DIFFUSE, KEEP_NORMAL, KEEP_SKIN };

struct GfxLinked {
    u32 draws, mats, nodes, lights;
    Draw *draw;
    Mat *mat;
    LightMat *light;
    Node *node;
    const u16 *group;               /* joint of each group of the skins */
    float center[3], extent[3], radius;     /* around everything, for lists with a single matrix */
    u16 at[R_COUNT + 1];            /* registers after the list */
    u8 tex_mode, keep;
    u8 needs_identity, lit;         /* the texture matrix before the list matters; it has LightMats */
    u32 keep_at, normal, last_node;
    u32 bytes;
};

/* --- linking -------------------------------------------------------------------------------------- */

typedef struct {
    Draw *draw; Mat *mat; Node *node; u16 *group;
    u32 draws, mats, nodes, groups, lights;
    u8 *faces; u32 face_bytes;
} Lists;

/* The planes of the strips of a batch, in the form of vtx_front. Triangles in the same plane share one, and a
 * strip with many planes is always visible. Returns the size in bytes, 0 when nothing would ever be left out;
 * p may be NULL. */
#define MOST_PLANES 6
#define SLACK 4.0f                  /* the eye must be this far behind a plane, in the units of the vertices */
static bool same_plane(const float *p, const float *n, float d) {
    return p[0] * n[0] + p[1] * n[1] + p[2] * n[2] > 0.999998f && __builtin_fabsf(p[3] - d) < SLACK * 0.5f;
}

static u32 write_faces(u16 *p, const DlVert *v, u32 n) {
    static float plane[DL_FACES_MAX][4];
    static u16 size[DL_FACES_MAX][2];
    const DlVert *end = v + n;
    u32 strips = 0, planes = 0;
    bool useful = false;
    while (v < end) {
        const DlVert *start = v;
        u32 first = planes;
        bool round = false;
        while (!(v++->col & DLV_END)) {}
        if (strips == DL_FACES_MAX - 1 || planes + MOST_PLANES >= DL_FACES_MAX) return 0;
        for (const DlVert *c = start + 2; c < v; c++) {
            const DlVert *a = c - 2, *b = c - 1;
            float e[3] = { b->x - a->x, b->y - a->y, b->z - a->z }, f[3] = { c->x - a->x, c->y - a->y, c->z - a->z };
            float m[3] = { e[1] * f[2] - e[2] * f[1], e[2] * f[0] - e[0] * f[2], e[0] * f[1] - e[1] * f[0] };
            float l = m[0] * m[0] + m[1] * m[1] + m[2] * m[2], d;
            if (l < 0.5f) continue;             /* no area */
            l = (c - start) & 1 ? -frsqrt(l) : frsqrt(l);
            m[0] *= l; m[1] *= l; m[2] *= l;
            d = SLACK - (m[0] * a->x + m[1] * a->y + m[2] * a->z);
            u32 k = first;
            while (k < planes && !same_plane(plane[k], m, d)) k++;
            if (k < planes) continue;
            if (planes - first == MOST_PLANES) { planes = first; round = true; break; }
            plane[planes][0] = m[0]; plane[planes][1] = m[1]; plane[planes][2] = m[2]; plane[planes][3] = d;
            planes++;
        }
        if (planes == first) {                  /* too many, or only triangles without area */
            plane[planes][0] = plane[planes][1] = plane[planes][2] = 0.0f;
            plane[planes++][3] = round ? 1.0f : -1.0f;
        } else useful = true;
        /* Belongs to the piece before when that has all of its planes. */
        u32 same = 0, before = strips ? first - size[strips - 1][0] : first;
        for (u32 i = first; i < planes; i++)
            for (u32 k = before; k < first; k++)
                if (same_plane(plane[k], plane[i], plane[i][3])) { same++; break; }
        if (same && same == planes - first) {
            size[strips - 1][1] += (u16)((v - start) * sizeof *v);
            planes = first;
            continue;
        }
        size[strips][0] = (u16)(planes - first);
        size[strips++][1] = (u16)((v - start) * sizeof *v);
    }
    if (!useful) return 0;
    u32 head = (2 + strips * 4 + 2 + 7) & ~7u;
    if (p) {
        *p++ = (u16)(head - 2);
        memcpy(p, size, strips * 4);
        p[strips * 2] = 0;
        memcpy((u8 *)p + head - 2, plane, planes * 16);
    }
    return head + planes * 16;
}

/* Walks through the operations. With l->draw == NULL it only counts. */
static bool walk(struct GfxLinked *f, Lists *l, const u32 *op, const u32 *end, const u32 *dl, const DlVert *v) {
    u16 at[R_COUNT + 1] = { NONE, NONE, NONE, NONE, NONE, NONE };
    s32 level[32];
    u32 mode = 2, cur = 0, keep = KEEP_LIVE, keep_at = 0, tex_mode = TM_LIVE, keep_node = 0;
    u32 state = 0, keep_state = 0;          /* counts the changes of the material */
    bool new_mat = true, open = false;      /* open: the last joint can still take a scale */

    memset(level, -1, sizeof level);
    l->draws = l->mats = l->groups = l->lights = l->face_bytes = 0;
    l->nodes = 1;
    f->normal = 0;
    for (; op < end; op++) {
        u32 a = *op & 0x0fffffff, kind = *op >> 28, cmd = kind == DP_CMD ? a >> 20 : 0;
        u32 o = kind == DP_CMD ? a & 0xfffff : a;
        if (kind == DP_TEXTURE) { at[R_TEX] = (u16)o; new_mat = true; state++; }
        else if (kind == DP_PALETTE) { at[R_PLTT] = (u16)o; new_mat = true; state++; }
        else if (kind == DP_ATTR) { at[R_ATTR] = (u16)o; new_mat = true; state++; }
        else if (kind == DP_RESTORE) {
            if (mode != 2 || level[dl[o] & 31] < 0) return false;
            cur = (u32)level[dl[o] & 31];
            open = false;
        } else if (kind == DP_CMD) {
            switch (cmd) {
            case 0x10: mode = dl[o] & 3; if (mode < 2) return false; break;
            case 0x13:
                if (mode != 2) return false;
                level[dl[o] & 31] = (s32)cur;
                open = false;
                break;
            case 0x15:
                if (mode != 3) return false;
                tex_mode = TM_IDENTITY;
                new_mat = true; state++;
                break;
            case 0x16:
                if (mode != 3) return false;
                tex_mode = TM_LOAD;
                at[R_COUNT] = (u16)o;
                new_mat = true; state++;
                break;
            case 0x19: case 0x1b:
                if (mode != 2) return false;
                if (cmd == 0x1b && open) {
                    if (l->node) l->node[cur].scale = (u16)o;
                    open = false;
                    break;
                }
                if (l->node) {
                    l->node[l->nodes].parent = (u16)cur;
                    l->node[l->nodes].mult = cmd == 0x19 ? (u16)o : (u16)NONE;
                    l->node[l->nodes].scale = cmd == 0x1b ? (u16)o : (u16)NONE;
                }
                cur = l->nodes++;
                open = cmd == 0x19;
                break;
            case 0x20: keep = KEEP_COLOR; keep_at = o; break;
            case 0x21: keep = KEEP_NORMAL; keep_at = o; keep_node = cur; keep_state = state; break;
            case 0x30:
                at[R_DIF] = (u16)o;
                if (dl[o] & 0x8000) { keep = KEEP_DIFFUSE; keep_at = o; }
                new_mat = true; state++;
                break;
            case 0x31: at[R_SPE] = (u16)o; new_mat = true; state++; break;
            default: return false;
            }
        } else if (kind == DP_BATCH || kind == DP_SKIN) {
            Draw d;
            memset(&d, 0, sizeof d);
            d.kind = kind == DP_BATCH ? DRAW_BATCH : DRAW_SKIN;
            d.v = v;
            d.node = (u16)cur;
            d.src = op + 1;
            d.keep = (u8)keep;
            d.keep_at = keep_at;
            d.groups = l->groups;
            bool uses_keep = false;
            if (kind == DP_BATCH) {
                const DlBatch *b = (const DlBatch *)(op + 1);
                memcpy(d.center, b->center, sizeof d.center);
                memcpy(d.extent, b->extent, sizeof d.extent);
                d.radius = b->radius;
                d.tags = b->colors ? (const u32 *)(b + 1) : NULL;
                d.n = (u16)b->n; d.colors = (u16)b->colors; d.lit = (u16)b->lit;
                for (u32 i = b->lit; i < b->colors; i++) if (d.tags[i] & DLV_KEEP) uses_keep = true;
                u32 bytes = write_faces(l->faces ? (u16 *)(l->faces + l->face_bytes) : NULL, v, b->n);
                if (bytes) d.faces = (u16 *)(l->faces + l->face_bytes);
                l->face_bytes += bytes;
                v += b->n;
                op += sizeof *b / 4 + b->colors;
            } else {
                const DlSkin *s = (const DlSkin *)(op + 1);
                const DlGroup *g = (const DlGroup *)(s + 1);
                for (u32 i = 0; i < s->groups; i++, g++) {
                    s32 n = g->restore == DL_NONE ? (s32)cur : level[dl[g->restore] & 31];
                    if (n < 0 || mode != 2) return false;
                    if (l->group) l->group[l->groups] = (u16)n;
                    l->groups++;
                }
                const u32 *tags = (const u32 *)g + s->strips;
                for (u32 i = 0; i < s->n; i++) if (tags[i] & DLV_LIT) d.lit = 1;
                if (s->loose) d.lit = 1;
                d.n = (u16)s->n;
                if (s->last_restore != DL_NONE) {
                    if (level[dl[s->last_restore] & 31] < 0) return false;
                    cur = (u32)level[dl[s->last_restore] & 31];
                }
                if (s->last_normal) f->normal = s->last_normal;
                open = false;
                v += s->n;
                op += a;
            }
            /* The colour of a normal can only be found with the joint and material of the batch. */
            if (uses_keep && keep == KEEP_NORMAL && (keep_node != d.node || keep_state != state)) return false;
            if (!uses_keep) d.keep = KEEP_COLOR;
            if (new_mat) {
                if (l->mat) {
                    Mat *m = &l->mat[l->mats];
                    memcpy(m->at, at, sizeof at);
                    m->tex_mode = (u8)tex_mode;
                    m->light = -1;
                }
                l->mats++;
                new_mat = false;
            }
            d.mat = (u16)(l->mats - 1);
            if (d.lit || d.keep == KEEP_NORMAL) {
                if (l->mat && l->mat[d.mat].light < 0) l->mat[d.mat].light = (s16)l->lights++;
                f->lit = 1;
            }
            if (tex_mode == TM_LIVE) f->needs_identity = 1;
            if (l->draw) l->draw[l->draws] = d;
            l->draws++;
            if (kind == DP_SKIN) keep = KEEP_SKIN;
        } else if (*op) return false;
    }
    if (mode != 2) return false;
    memcpy(f->at, at, sizeof at);
    f->tex_mode = (u8)tex_mode;
    f->keep = (u8)keep;
    f->keep_at = keep_at;
    f->last_node = cur;
    return true;
}

struct GfxLinked *gfx3d_link(const u32 *ops, u32 count, const u32 *dl, u32 size, const DlVert *v) {
    struct GfxLinked f;
    Lists l;
    memset(&f, 0, sizeof f);
    memset(&l, 0, sizeof l);
    if (size / 4 >= NONE || !walk(&f, &l, ops, ops + count, dl, v) || !l.draws || l.nodes > GFX_JOINTS) return NULL;

    u32 lights = f.lit ? l.mats : 0;
    u32 bytes = 32 * ((sizeof f + 31) / 32) + l.draws * sizeof(Draw) + l.mats * sizeof(Mat) + l.nodes * sizeof(Node)
                + lights * sizeof(LightMat) + l.face_bytes + 8 + l.groups * 2;
    u8 *p = memalign(32, bytes);
    if (!p) return NULL;
    memset(p, 0, bytes);
    struct GfxLinked *r = (struct GfxLinked *)p;
    p += 32 * ((sizeof f + 31) / 32);
    l.draw = f.draw = (Draw *)p; p += l.draws * sizeof(Draw);
    l.mat = f.mat = (Mat *)p; p += l.mats * sizeof(Mat);
    l.node = f.node = (Node *)p; p += l.nodes * sizeof(Node);
    f.light = (LightMat *)p; p += lights * sizeof(LightMat);
    p = (u8 *)(((uintptr_t)p + 7) & ~(uintptr_t)7);     /* the planes are read as pairs of numbers */
    l.faces = p; p += l.face_bytes;
    l.group = (u16 *)p; f.group = l.group;
    walk(&f, &l, ops, ops + count, dl, v);
    f.draws = l.draws; f.mats = l.mats; f.nodes = l.nodes; f.lights = l.lights;
    f.bytes = bytes;
    if (f.nodes == 1) {
        float lo[3] = { 1e9f, 1e9f, 1e9f }, hi[3] = { -1e9f, -1e9f, -1e9f };
        for (u32 i = 0; i < f.draws; i++)
            for (int k = 0; k < 3; k++) {
                const Draw *d = &f.draw[i];
                if (d->kind != DRAW_BATCH) { hi[0] = 1e9f; break; }
                if (d->center[k] - d->extent[k] < lo[k]) lo[k] = d->center[k] - d->extent[k];
                if (d->center[k] + d->extent[k] > hi[k]) hi[k] = d->center[k] + d->extent[k];
            }
        for (int k = 0; k < 3; k++) { f.center[k] = (lo[k] + hi[k]) * 0.5f; f.extent[k] = (hi[k] - lo[k]) * 0.5f; }
        f.radius = hi[0] >= 1e9f ? -1.0f : __builtin_sqrtf(f.extent[0] * f.extent[0] + f.extent[1] * f.extent[1] + f.extent[2] * f.extent[2]);
    }
    *r = f;
    return r;
}

u32 gfx3d_linked_bytes(const struct GfxLinked *f) { return f ? f->bytes : 0; }

/* --- joints -------------------------------------------------------------------------------------------- */

#define FX (1.0f / 4096.0f)

/* The list that is being drawn. */
void vtx_front(void *job);          /* gfx3d_vtx.s */

static struct {
    const struct GfxLinked *f;
    const u32 *dl;
    Mat4 root;                      /* model to picture */
    Mat4 clip[GFX_JOINTS];
    float light[2][4];              /* the only light in the space of the model */
    u32 done[GFX_JOINTS / 32 + 1];  /* bit for each finished clip matrix */
    struct {                        /* for vtx_front in gfx3d_vtx.s */
        float eye[4];               /* the camera in the space of joint eye_node; [3]: 1, or 0 for a mirrored one */
        GfxPart *part;
        const DlVert *v;
        const u16 *faces;
    } front __attribute__((aligned(8)));
    u32 eye_node;
    u32 node, lit_node;             /* joint in XMTRX, and that of the light vectors in the LightRun */
    float grow;                     /* of the root matrix */
    const Mat *mat;                 /* in the registers */
    const LightMat *lit_mat;
    u32 key;                        /* gfx3d_hdr_key() */
    u32 lit_by;                     /* POLYGON_ATTR bits of the light in run.light */
    u32 live[R_COUNT];              /* the registers before the list */
} run __attribute__((aligned(32)));

static GfxRange sRange __attribute__((aligned(32)));

/* Largest change of a length by the first three rows of m: exact when they are at right angles. */
static float growth(const float *m) {
    float xx = fipr_magnitude_sqr(m[0], m[1], m[2], 0.0f), yy = fipr_magnitude_sqr(m[4], m[5], m[6], 0.0f);
    float zz = fipr_magnitude_sqr(m[8], m[9], m[10], 0.0f);
    float xy = __builtin_fabsf(fipr(m[0], m[1], m[2], 0.0f, m[4], m[5], m[6], 0.0f));
    float xz = __builtin_fabsf(fipr(m[0], m[1], m[2], 0.0f, m[8], m[9], m[10], 0.0f));
    float yz = __builtin_fabsf(fipr(m[4], m[5], m[6], 0.0f, m[8], m[9], m[10], 0.0f));
    float a = xx + xy + xz, b = yy + xy + yz, c = zz + xz + yz;
    if (b > a) a = b;
    if (c > a) a = c;
    return a > 0.0f ? a * frsqrt(a) * 1.0001f : 0.0f;
}

static inline u32 add_words(u32 sum, const u32 *p, u32 n) {
    for (; n; n--) sum = (sum << 5 | sum >> 27) + *p++;
    return sum;
}

static void __attribute__((noinline)) update_node(Node *n, const Node *parent, const u32 *dl) {
    static Mat4 local, turn;
    bool top = parent == run.f->node;
    if (n->mult != NONE) {
        const s32 *p = (const s32 *)&dl[n->mult];
        for (int r = 0; r < 4; r++, p += 3) {
            local[r][0] = (float)p[0] * FX; local[r][1] = (float)p[1] * FX; local[r][2] = (float)p[2] * FX;
            local[r][3] = r == 3 ? 1.0f : 0.0f;
        }
    } else {
        memset(local, 0, sizeof local);
        local[0][0] = local[1][1] = local[2][2] = local[3][3] = 1.0f;
    }
    if (top) memcpy(n->vec, local, sizeof n->vec);
    else {
        memset(turn, 0, sizeof turn);
        memcpy(turn, parent->vec, sizeof parent->vec);
        static Mat4 product;
        mtx_mul(product, local, turn);
        memcpy(n->vec, product, sizeof n->vec);
    }
    if (n->scale != NONE) {
        const s32 *p = (const s32 *)&dl[n->scale];
        for (int r = 0; r < 3; r++) {
            float k = (float)p[r] * FX;
            local[r][0] *= k; local[r][1] *= k; local[r][2] *= k;
        }
    }
    if (top) memcpy(n->pos, local, sizeof local);
    else mtx_mul(n->pos, local, (float (*)[4])parent->pos);
    n->grow = growth(n->pos[0]);
}

static void update_nodes(const struct GfxLinked *f, const u32 *dl) {
    u32 changed[GFX_JOINTS / 32 + 1] = { 0 };
    for (u32 i = 1; i < f->nodes; i++) {
        Node *n = &f->node[i];
        u32 sum = 1;
        __builtin_prefetch(&n[1].grow);
        if (n->mult != NONE) sum = add_words(sum, &dl[n->mult], 12);
        if (n->scale != NONE) sum = add_words(sum, &dl[n->scale], 3);
        if (!sum) sum = 1;
        if (sum == n->sum && !(changed[n->parent / 32] >> n->parent % 32 & 1)) continue;
        n->sum = sum;
        changed[i / 32] |= 1u << i % 32;
        update_node(n, &f->node[n->parent], dl);
    }
}

static void use_node(u32 i) {
    if (run.node == i) return;
    run.node = i;
    ge.clip = run.clip[i];
    ge.planes_dirty = true;
    if (run.done[i / 32] >> i % 32 & 1) {
        mtx_use(run.clip[i]);
    } else {
        run.done[i / 32] |= 1u << i % 32;
        clip_matrix(run.clip[i], i ? run.f->node[i].pos : ge.pos, i ? run.root : ge.view);
    }
    gfx3d_set_range(&sRange, i ? run.grow * run.f->node[i].grow : run.grow);
}

/* The point that the matrix sends to x = y = w = 0. */
static void __attribute__((noinline)) find_eye(void) {
    float (*c)[4] = ge.clip;
    float a[3], k[3], det, q;
    run.eye_node = run.node;
    for (int i = 0; i < 3; i++) {           /* cross products of the columns y and w */
        int j = i == 2 ? 0 : i + 1, l = i == 0 ? 2 : i - 1;
        a[i] = c[j][1] * c[l][2] - c[l][1] * c[j][2];
    }
    det = c[0][0] * a[0] + c[1][0] * a[1] + c[2][0] * a[2];
    run.front.eye[3] = 0.0f;
    if (!(det > 0.0f)) return;
    q = -1.0f / det;
    for (int i = 0; i < 3; i++) {
        int j = i == 2 ? 0 : i + 1, l = i == 0 ? 2 : i - 1;
        k[i] = c[3][0] * a[i] + c[3][1] * (c[j][2] * c[l][0] - c[l][2] * c[j][0]) + c[3][2] * (c[j][0] * c[l][1] - c[l][0] * c[j][1]);
        run.front.eye[i] = k[i] * q;
    }
    run.front.eye[3] = 1.0f;
}

/* --- materials ------------------------------------------------------------------------------------------- */

static inline u32 word(const u16 *at, u32 i, const u32 *dl) {
    return at[i] != NONE ? dl[at[i]] : run.live[i];
}

/* Everything that follows from the words of a material. */
static void __attribute__((noinline)) make_mat(Mat *m, const u32 *dl) {
    for (u32 i = 0; i < R_COUNT; i++) m->val[i] = word(m->at, i, dl);
    ge.teximage = m->val[R_TEX];
    ge.pltt = m->val[R_PLTT] & 0x1fff;
    ge.attr = ge.attr_next = m->val[R_ATTR];
    if (m->tex_mode != TM_LIVE) ge_set_tex(m->tex_mode == TM_LOAD ? &dl[m->at[R_COUNT]] : NULL);
    m->tex_sum = m->tex_mode == TM_LOAD ? add_words(1, &dl[m->at[R_COUNT]], 16) : 0;
    m->hdr = gfx3d_find_header();
    m->key = gfx3d_hdr_lasts(m->hdr) ? gfx3d_hdr_key() : 0;
    m->alpha = ge.alpha;
    m->us = ge.uv[0]; m->vs = ge.uv[4];
    m->uv[0] = ge.uv[1]; m->uv[1] = ge.uv[2]; m->uv[2] = ge.uv[3]; m->uv[3] = ge.uv[5];
    m->how = ge.hidden ? HOW_HIDDEN : ge.special || (m->light >= 0 && !ge_simple_light(ge.attr & 15)) ? HOW_SPECIAL
             : m->uv[0] != 0.0f || m->uv[1] != 0.0f || m->uv[2] != 0.0f || m->uv[3] != 0.0f ? HOW_MATRIX : HOW_SCALE;
}

/* Brings the registers for a material up to date. */
static void use_mat(Mat *m, const u32 *dl) {
    const u16 *at = m->at;
    run.mat = m;
    if (m->key != run.key || word(at, R_TEX, dl) != m->val[R_TEX]
        || (word(at, R_PLTT, dl) ^ m->val[R_PLTT]) & 0x1fff || (word(at, R_ATTR, dl) ^ m->val[R_ATTR]) & ATTR_USED
        || (m->tex_mode == TM_LOAD && add_words(1, &dl[at[R_COUNT]], 16) != m->tex_sum)) {
        make_mat(m, dl);
        run.key = gfx3d_hdr_key();
    }
    if (m->how == HOW_HIDDEN) return;
    ge.attr = m->val[R_ATTR];
    ge.alpha = m->alpha;
    ge.uv[0] = gfx3d_vtx.us = m->us; ge.uv[4] = gfx3d_vtx.vs = m->vs;
    if (m->how == HOW_MATRIX) {
        ge.uv[1] = m->uv[0]; ge.uv[2] = m->uv[1]; ge.uv[3] = m->uv[2]; ge.uv[5] = m->uv[3];
    } else {
        ge.uv[1] = ge.uv[2] = ge.uv[3] = ge.uv[5] = 0.0f;
    }
    if (m->how == HOW_SPECIAL) return;
    ge.hidden = false;
    gfx3d_put_header(m->hdr);
}

/* Light of the current material and joint. */
static void use_light(const Mat *m, const u32 *dl) {
    LightMat *l = &run.f->light[m->light];
    if (run.lit_mat != l) {
        u32 dif = word(m->at, R_DIF, dl), spe = word(m->at, R_SPE, dl), attr = m->val[R_ATTR] & 15, color = ge_light_color(attr);
        if (l->dif != dif || l->spe != spe || l->color != color || l->attr != attr) {
            l->dif = dif; l->spe = spe; l->color = color; l->attr = attr;
            ge_light_colors(&l->c, dif, spe, attr);
        }
        run.lit_mat = l;
        ge_run_colors(&l->c, m->alpha);
    }
    if (run.lit_by != (m->val[R_ATTR] & 15)) {
        run.lit_by = m->val[R_ATTR] & 15;
        run.lit_node = ~0u;
        ge_root_light(run.light, run.lit_by);
    }
    if (run.lit_node != run.node) {
        run.lit_node = run.node;
        ge_run_vectors(run.node ? run.f->node[run.node].vec : NULL, run.light);
    }
}

/* --- drawing ---------------------------------------------------------------------------------------------- */

static u32 keep_color(const Draw *d, const u32 *dl) {
    u32 c = dl[d->keep_at];
    switch (d->keep) {
    case KEEP_COLOR: return ge_rgb15(c);
    case KEEP_DIFFUSE: return ge_rgb15(c);
    case KEEP_NORMAL: ge_light_run(&c, &c, 1); return c & 0xffffff;
    }
    return ge.color;
}

/* Kinds of polygon that only the general code knows. Its registers are set, the matrices are put into the
 * levels of the stack where it looks for them. */
static void __attribute__((noinline)) draw_special(const Draw *d, const u32 *dl) {
    const struct GfxLinked *f = run.f;
    Mat *m = &f->mat[d->mat];
    u32 color = ge.color;
    ge.teximage = m->val[R_TEX];
    ge.pltt = m->val[R_PLTT] & 0x1fff;
    ge.attr_next = m->val[R_ATTR];
    ge.hdr_dirty = ge.uv_dirty = true;
    if (m->tex_mode != TM_LIVE) ge_set_tex(m->tex_mode == TM_LOAD ? &dl[m->at[R_COUNT]] : NULL);
    ge_set_material(word(m->at, R_DIF, dl), word(m->at, R_SPE, dl));
    ge_enter_node(-1, d->node ? f->node[d->node].pos[0] : NULL, f->node[d->node].vec[0]);
    if (d->kind == DRAW_BATCH) {
        if (d->keep != KEEP_LIVE) ge.color = d->keep == KEEP_NORMAL ? ge_light(dl[d->keep_at]) : keep_color(d, dl);
        gfx3d_batch(d->src, d->v);
    } else {
        const DlSkin *s = d->src;
        const DlGroup *g = (const DlGroup *)(s + 1);
        for (u32 i = 0; i < s->groups; i++) {
            u32 n = f->group[d->groups + i];
            if (g[i].restore != DL_NONE) ge_enter_node((s32)(dl[g[i].restore] & 31), n ? f->node[n].pos[0] : NULL, f->node[n].vec[0]);
        }
        gfx3d_skin(s, d->v, dl);
        color = ge.color;
    }
    ge_leave_node();
    ge.color = color;
    ge.uv_dirty = true;
    run.node = ~0u;
    run.lit_mat = NULL;
    run.lit_node = ~0u;
    run.mat = NULL;
    run.key = gfx3d_hdr_key();
}

static void draw_batch(const Draw *d, GfxPart *part, u32 kind, const u32 *dl) {
    static u32 colors[DL_BATCH_COLORS] __attribute__((aligned(32)));
    const u32 *tags = d->tags;
    if (tags) {
        u32 n = d->colors, i = d->lit;
        if (i || d->keep == KEEP_NORMAL) use_light(run.mat, dl);
        if (i) ge_light_run(colors, tags, i);
        if (i < n) {
            u32 keep = keep_color(d, dl);
            for (; i < n; i++) colors[i] = (tags[i] & DLV_KEEP ? keep : tags[i] & 0xffffff) | ge.alpha;
        }
    }
    u8 *start = ge.out->p;
    if (kind == BOX_CLIP || run.mat->how != HOW_SCALE || start + d->n * 32 > ge.out->end) {
        gfx3d_run_batch(part, d->n, kind, tags ? colors : NULL);
        return;
    }
    VtxRun *r = &gfx3d_vtx;
    r->part = part;
    r->d = (OutVert *)start;
    if (tags) {
        r->color = (u32)(uintptr_t)colors;
        vtx_run_all_tab(r);
    } else {
        r->color = ge.alpha;
        vtx_run_all(r);
    }
    ge.out->p = (u8 *)r->d;
    u32 n = (u32)((u8 *)r->d - start) / 32;
    ge.vtx_count += n;
    ge.poly_count += n / 2;
}

static void draw_skin(const Draw *d, const u32 *dl) {
    const DlSkin *s = d->src;
    const DlGroup *g = (const DlGroup *)(s + 1), *groups_end = g + s->groups;
    const u32 *strip = (const u32 *)groups_end, *tags = strip + s->strips;
    const u16 *joint = run.f->group + d->groups;
    const DlLoose *loose = (const DlLoose *)(tags + s->n);
    const DlVert *v = d->v;
    u32 alpha = ge.alpha, *argb = gfx3d_skin_begin(s->n);
    for (; g < groups_end; g++, joint++) {
        u32 k = g->n, i = 0;
        use_node(*joint);
        if (d->lit) use_light(run.mat, dl);
        if (g->lit) { ge_light_run(argb, tags, k); i = k; }
        for (; i < k; i++) {
            if (tags[i] & DLV_LIT) ge_light_run(&argb[i], &tags[i], 1);
            else argb[i] = (tags[i] & 0xffffff) | alpha;
        }
        if (s->loose)
            for (i = 0; i < s->loose; i++)
                if (loose[i].group == (u32)(joint - run.f->group) - d->groups) ge_light_run(&gfx3d_loose[i], &loose[i].tag, 1);
        gfx3d_skin_group(v, k);
        v += k;
        tags += k;
    }
    if (s->keeps) gfx3d_skin_keep(d->v, tags - s->n, s->n);
    gfx3d_skin_end(strip, s->strips, s->n);
}

/* The registers as the commands of the list would leave them. The levels of the matrix stack and the
 * current matrix do not follow: every list stores a level before it uses it, and the game loads a matrix
 * before each list. */
static void leave(const struct GfxLinked *f, const u32 *dl) {
    ge.teximage = word(f->at, R_TEX, dl);
    ge.pltt = word(f->at, R_PLTT, dl) & 0x1fff;
    ge.attr_next = word(f->at, R_ATTR, dl);
    ge_set_material(word(f->at, R_DIF, dl), word(f->at, R_SPE, dl));
    ge.hdr_dirty = ge.uv_dirty = true;
    if (f->tex_mode != TM_LIVE) ge_set_tex(f->tex_mode == TM_LOAD ? &dl[f->at[R_COUNT]] : NULL);
    if (f->keep == KEEP_COLOR || f->keep == KEEP_DIFFUSE) ge.color = ge_rgb15(dl[f->keep_at]);
    if (f->normal) ge.normal = f->normal;
    ge.clip_dirty = ge.light_dirty = true;
}

bool gfx3d_run(struct GfxLinked *f, const u32 *dl) {
    if (ge.mode != 2 || (f->needs_identity && !ge_tex_identity())) return false;
    const Draw *d = f->draw, *end = d + f->draws;
    static GfxPart part[DL_FACES_MAX + 1] __attribute__((aligned(32)));
    u32 all = BOX_CLIP;

    ge_begin_list();
    run.f = f;
    run.dl = dl;
    run.node = run.lit_node = run.eye_node = ~0u;
    run.mat = NULL;
    run.lit_mat = NULL;
    run.lit_by = 0;
    run.key = gfx3d_hdr_key();
    run.live[R_TEX] = ge.teximage; run.live[R_PLTT] = ge.pltt; run.live[R_ATTR] = ge.attr_next;
    ge_get_material(&run.live[R_DIF], &run.live[R_SPE]);
    memset(run.done, 0, sizeof run.done);
    run.grow = growth(ge.pos[0]);
    if (f->nodes > 1) {
        update_nodes(f, dl);
        mtx_mul(run.root, ge.pos, ge.view);
    } else if (f->radius >= 0.0f) {
        use_node(0);
        all = gfx3d_classify(f->center, &sRange);
        if (all == BOX_OUTSIDE) goto out;
    }

    for (; d < end; d++) {
        u32 kind = all;
        Mat *m = &f->mat[d->mat];
        __builtin_prefetch(d + 1);
        __builtin_prefetch(&d[1].tags);
        if (d->faces) __builtin_prefetch(d->faces);
        if (run.mat != m) __builtin_prefetch(m);
        if (d->kind == DRAW_BATCH) {
            use_node(d->node);
            if (kind == BOX_CLIP && (kind = gfx3d_classify(d->center, &sRange)) == BOX_OUTSIDE) continue;
        }
        if (run.mat != m && m->at[R_TEX] != NONE) __builtin_prefetch(&dl[m->at[R_TEX]]);
        part[0].v = d->v; part[0].end = d->v + d->n; part[1].v = NULL;
        if (d->faces && (word(m->at, R_ATTR, dl) & 0xc0) == 0x80) {     /* only front sides are drawn */
            if (run.eye_node != run.node) find_eye();
            if (run.front.eye[3] != 0.0f) {
                run.front.part = part;
                run.front.v = d->v;
                run.front.faces = d->faces;
                vtx_front(&run.front);
                if (!part[0].v) continue;
            }
        }
        if (run.mat != m) use_mat(m, dl);
        if (m->how == HOW_HIDDEN || ge.hidden) continue;
        if (m->how == HOW_SPECIAL) { draw_special(d, dl); continue; }
        if (d->kind == DRAW_BATCH) draw_batch(d, part, kind, dl);
        else draw_skin(d, dl);
    }
out:
    leave(f, dl);
    ge_update_counters();
    return true;
}
