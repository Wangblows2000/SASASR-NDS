/* The SDK functions of the 3D side, as the game calls them, on top of the native geometry engine. */
#include "gfx3d.h"
#include <string.h>

/* The SDK headers cannot be combined with those of KOS; this is the layout of gx_g3c.h. */
typedef struct {
    u8 *curr_cmd;           /* next command byte */
    u32 *curr_param;        /* next parameter word */
    u32 *bottom;            /* start of the buffer */
    u32 length;             /* its size in bytes, not checked */
    BOOL param0_cmd_flg;    /* the command word so far ends in a command without parameters */
} GXDLInfo;
typedef void (*DoneCallback)(void *arg);
void G3CS_Direct1(GXDLInfo *d, u8 op, u32 v);

static inline void ge1(u32 op, u32 v) { ge_exec(op, &v); }

/* --- engine set-up (G3X) ---------------------------------------------------------------------------- */

static void default_attributes(void) {
    ge1(0x29, 0x001f0080);      /* opaque, front faces, no lights */
    ge1(0x2a, 0);
    ge1(0x2b, 0);
}

void G3X_ClearFifo(void) {}

void G3X_ResetMtxStack(void) {
    static const u8 modes[] = { 3, 0, 2 };
    for (u32 i = 0; i < sizeof modes; i++) {
        ge1(0x10, modes[i]);
        ge_exec(0x15, NULL);
    }
    ge.pos_sp = ge.proj_sp = 0;
}

void G3X_InitMtxStack(void) { G3X_ResetMtxStack(); }

void G3X_InitTable(void) {
    static const u32 no_shine[32];
    memset(&dc_reg[0x330], 0, 0x10);    /* edge colours */
    memset(&dc_reg[0x360], 0, 0x60);    /* fog and toon tables */
    ge_exec(0x34, no_shine);
}

void G3X_Init(void) {
    gfx3d_init();
    if (ge.prim >= 0) gfx3d_imm_end();
    R32(0x010) = 0;
    R_DISP3DCNT = 0x10 | 1;             /* anti-aliasing; textures are always on */
    R32(0x600) = 0x80000000u;
    R32(0x350) = 0;
    R32(0x354) = 0x7fff;
    R32(0x358) = 0;
    R16(0x35c) = 0;
    R16(0x008) &= ~3;
    G3X_InitMtxStack();
    G3X_InitTable();
    default_attributes();
}

void G3X_Reset(void) {
    if (ge.prim >= 0) gfx3d_imm_end();
    G3X_ResetMtxStack();
    default_attributes();
}

s32 G3X_GetMtxStackLevelPV(u8 *level) { *(u32 *)level = ge.pos_sp; return 0; }
s32 G3X_GetMtxStackLevelPJ(u8 *level) { *(u32 *)level = ge.proj_sp; return 0; }

/* A change of the fog switch alters the headers of polygons with fog. */
void G3X_SetFog(s32 enable, s32 mode, s32 shift, s32 offset) {
    u32 v = R_DISP3DCNT & ~0x3080u;
    if (enable) {
        R16(0x35c) = offset;
        v = (v & ~0xf40u) | 0x80 | shift << 8 | mode << 6;
    }
    R_DISP3DCNT = v;
    ge.hdr_dirty = true;
}

void G3X_SetFogTable(s32 table) { memcpy(&dc_reg[0x360], (const void *)table, 32); }
void G3X_SetToonTable(s32 table) { memcpy(&dc_reg[0x380], (const void *)table, 64); }

void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 id, BOOL fog) {
    R32(0x350) = color | alpha << 16 | id << 24 | (fog ? 0x8000 : 0);
    R16(0x354) = depth;
}

/* Limit for the size of one-dot polygons: the PVR draws these like any other. */
void G3X_SetDisp1DotDepth(s32 w) { R16(0x610) = (w >> 9) & 0x7fff; }

/* --- immediate commands (G3) ------------------------------------------------------------------------- */

void G3_LoadMtx44(s32 m) { ge_exec(0x16, (const u32 *)m); }
void G3_LoadMtx43(s32 m) { ge_exec(0x17, (const u32 *)m); }
void G3_Shininess(s32 table) { ge_exec(0x34, (const u32 *)table); }

/* --- display list writer (G3C) ------------------------------------------------------------------------ */
/* Four command bytes share a word, their parameters follow. curr_cmd points to the next command
 * byte, curr_param to the next parameter. */

void G3_BeginMakeDL(u8 *info, s32 buf, s32 size) {
    GXDLInfo *d = (GXDLInfo *)info;
    d->bottom = (u32 *)buf;
    d->curr_cmd = (u8 *)buf;
    d->curr_param = d->bottom + 1;
    d->length = size;
    d->param0_cmd_flg = FALSE;
}

/* Moves on by one command with n parameters, and to a new command word after the fourth. */
static void advance(GXDLInfo *d, u32 n) {
    d->curr_param += n;
    d->curr_cmd++;
    if ((uintptr_t)d->curr_cmd & 3) return;
    if (d->param0_cmd_flg) {            /* a word that ends without a parameter gets an empty one */
        *d->curr_param++ = 0;
        d->param0_cmd_flg = FALSE;
    }
    d->curr_cmd = (u8 *)d->curr_param++;
}

static void append(GXDLInfo *d, u32 op, u32 v) {
    G3CS_Direct1(d, op, v);
    advance(d, 1);
}

u32 G3_EndMakeDL(GXDLInfo *d) {
    if (d->curr_cmd == (u8 *)d->bottom) return 0;
    if ((uintptr_t)d->curr_cmd & 3) {
        while ((uintptr_t)d->curr_cmd & 3) *d->curr_cmd++ = 0;
        if (d->param0_cmd_flg) {
            *d->curr_param++ = 0;
            d->param0_cmd_flg = FALSE;
        }
        d->curr_cmd = (u8 *)d->curr_param;
    }
    return (u32)(d->curr_cmd - (u8 *)d->bottom);
}

void G3CS_Direct0(u8 *info, s32 op) {
    GXDLInfo *d = (GXDLInfo *)info;
    if (op && ((uintptr_t)d->curr_cmd & 3)) d->param0_cmd_flg = TRUE;
    *d->curr_cmd = op;
}

void G3CS_Direct1(GXDLInfo *d, u8 op, u32 v) {
    d->param0_cmd_flg = FALSE;
    *d->curr_cmd = op;
    *d->curr_param = v;
}

void G3C_UpdateGXDLInfo(u8 *info, s32 n) { advance((GXDLInfo *)info, n); }

static inline u32 pair(u32 a, u32 b) { return (a & 0xffff) | b << 16; }

void G3C_TexCoord(GXDLInfo *d, fx32 s, fx32 t) { append(d, 0x22, pair(s >> 8, t >> 8)); }
void G3C_VtxXY(GXDLInfo *d, s32 x, s32 y) { append(d, 0x25, pair(x, y)); }
void G3C_VtxXZ(GXDLInfo *d, s32 x, s32 z) { append(d, 0x26, pair(x, z)); }
void G3C_Vtx10(GXDLInfo *d, fx32 x, fx32 y, fx32 z) {
    append(d, 0x24, (x >> 6 & 0x3ff) | (y >> 6 & 0x3ff) << 10 | (z >> 6 & 0x3ff) << 20);
}
void G3C_TexImageParam(GXDLInfo *d, u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 clear0, u32 addr) {
    append(d, 0x2a, addr >> 3 | rep << 16 | flip << 18 | s << 20 | t << 23 | fmt << 26 | clear0 << 29 | gen << 30);
}
void G3C_TexPlttBase(s32 info, s32 addr, s32 fmt) {
    append((GXDLInfo *)info, 0x2b, (u32)addr >> (fmt == 2 ? 3 : 4));
}
void G3C_Begin(s32 info, s32 type) { append((GXDLInfo *)info, 0x40, type); }
void G3C_End(s32 info) {
    G3CS_Direct0((u8 *)info, 0x41);
    advance((GXDLInfo *)info, 0);
}

/* --- command buffer of NitroSystem (NNS_G3dGe) --------------------------------------------------------- */
/* Commands take effect at once, so there is nothing to flush or wait for. */

void NNS_G3dGeFlushBuffer(void) {}
void NNS_G3dGeWaitSendDL(void) {}
void NNS_G3dGeUseFastDma(s32 on) { (void)on; }

void NNS_G3dGeBufferOP_N(u32 op, const u32 *params, u32 n) {
    if (op < 0x100 && ge_param_count[op] <= n) ge_exec(op, params);
    else ge_run(op, params, params + n);
}

void NNS_G3dGeSendDL(const u32 *dl, u32 size) { gfx3d_dl_call(dl, size); }

/* --- display list transfers (MI) -------------------------------------------------------------------------- */
/* The list is drawn before these return; the completion callback runs in the caller's context. */

void MI_SendGXCommand(u32 ch, const void *dl, u32 size) {
    const u32 *w = dl;
    (void)ch;
    if (size >= 4) ge_run(w[0], w + 1, w + size / 4);
}

void MI_SendGXCommandAsync(u32 ch, u32 dl, u32 size, DoneCallback done, void *arg) {
    (void)ch;
    gfx3d_dl_call((const u32 *)dl, size);
    if (done) done(arg);
}

void MI_SendGXCommandAsyncFast(u32 ch, u32 dl, u32 size, DoneCallback done, void *arg) {
    MI_SendGXCommandAsync(ch, dl, size, done, arg);
}

/* --- texture banks (GX) -------------------------------------------------------------------------------------- */
/* Texture memory is a plain array here. The bank masks only answer the size queries. */

static u32 sTexBanks, sPlttBanks;

static u32 swap_banks(u32 *banks, u32 mask) {
    u32 old = *banks;
    *banks = mask;
    return old;
}

void GX_SetBankForTex(s32 mask) { sTexBanks = mask; }
void GX_SetBankForTexPltt(s32 mask) { sPlttBanks = mask; }
u32 GX_ResetBankForTex(void) { return swap_banks(&sTexBanks, 0); }
u32 GX_ResetBankForTexPltt(void) { return swap_banks(&sPlttBanks, 0); }
u32 GX_DisableBankForTex(void) { return swap_banks(&sTexBanks, 0); }
u32 GX_DisableBankForTexPltt(void) { return swap_banks(&sPlttBanks, 0); }

/* Banks A-D hold 128 KB each. */
u32 GX_GetSizeOfTex(void) { return (u32)__builtin_popcount(sTexBanks & 15) * 0x20000; }

/* Bank E (bit 4) holds 64 KB, F and G 16 KB each. */
u32 GX_GetSizeOfTexPltt(void) {
    return (sPlttBanks & 0x10 ? 0x10000 : 0) + (sPlttBanks & 0x20 ? 0x4000 : 0) + (sPlttBanks & 0x40 ? 0x4000 : 0);
}
