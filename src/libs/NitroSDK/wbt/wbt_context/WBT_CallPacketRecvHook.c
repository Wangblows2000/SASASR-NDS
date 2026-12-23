#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 state;
    u8 f1;
    u8 pad2[2];
    u32 fileId;
    u32 ofs;
    u8 padc[0x24 - 0xc];
} UnkInfo_020dc4f4;

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[4];
    u32 f14;
    u8 pad18[0x24 - 0x18];
} UnkRecv_020dc4f4;

typedef struct {
    u32 state;
    u8 pad4[4];
    u16 f8;
    u8 pada[0x14 - 0xa];
    u32 f14;
} UnkReq_020dc4f4;

typedef struct {
    u16 f0;
    s16 f2;
    s16 f4;
    u8 pad6[3];
    u8 f9;
} UnkSub_020dc4f4;

typedef struct {
    u8 *req;
    u8 pad4[0x24 - 4];
    union {
        u32 id;
        UnkSub_020dc4f4 s;
    } u24;
    u8 pad30[0xac - 0x30];
    UnkInfo_020dc4f4 info[16];
    u8 pad2ec_[0x2ec - 0xac - 16 * 0x24];
    s32 f2ec;
    s16 f2f0;
    s16 f2f2;
    u8 pad2f4[0x30c - 0x2f4];
    u32 mask;
} UnkCtx_020dc4f4;

typedef struct {
    u32 len;
    u32 flags;
    u32 f8;
} UnkCmdLen_020dc4f4;

typedef struct {
    u32 f0;
    u32 len;
    u32 parent : 1;
    u32 child : 1;
    u32 : 30;
} UnkCmd_020dc4f4;

extern UnkCmdLen_020dc4f4 data_02102c94[];
extern UnkCmd_020dc4f4 kCommandInfo_wbt[];

void MI_CpuCopy8(const void *src, void *dst, u32 n);
void WBTi_CompleteCommand(UnkCtx_020dc4f4 *ctx, u32 cmd, u32 aid);
void WBTi_NotifyPeerEvent(UnkCtx_020dc4f4 *ctx, u32 ev, u32 aid, u32 arg);
BOOL WBTi_StoreRecvPacket(UnkRecv_020dc4f4 *e, u32 ofs, s32 size, const u8 *src);

static inline u16 Get16_020dc4f4(const void *ptr) {
    const u8 *p = (const u8 *)ptr;
    return (u16)(p[0] | (p[1] << 8));
}

static inline u32 Get32_020dc4f4(const void *ptr) {
    const u8 *p = (const u8 *)ptr;
    return (u32)(p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24));
}

void WBT_CallPacketRecvHook(UnkCtx_020dc4f4 *ctx, u32 aid, const u8 *buf, u32 len) {
    u16 bitmap;
    s32 self;
    UnkRecv_020dc4f4 *e;
    u32 bit;
    UnkInfo_020dc4f4 *info;
    u8 cmd;

    info = &ctx->info[aid];
    bit = 1 << aid;

    ctx->mask &= ~bit;
    if (buf == NULL || len < 4) {
        return;
    }
    cmd = buf[0];
    bitmap = (u16)(buf[1] | (buf[2] << 8));
    info->f1 = buf[3];
    info->state = cmd;
    self = ctx->f2ec;
    if (self != -1 && ((1 << self) & bitmap) && cmd < 0x11) {
        if (len >= data_02102c94[cmd].len) {
            if (kCommandInfo_wbt[cmd].parent) {
                if (cmd == 1) {
                } else if (cmd == 2) {
                    UnkSub_020dc4f4 *s = &ctx->u24.s;
                    s->f2 = Get16_020dc4f4(buf + 4);
                    s->f4 = Get16_020dc4f4(buf + 6);
                    ctx->u24.s.f0 = 0;
                    if (self != 0) {
                        ctx->f2f2 = s->f4;
                        ctx->f2f0 = s->f2;
                    }
                    ctx->mask |= bit;
                } else if (cmd == 10) {
                    UnkSub_020dc4f4 *s = &ctx->u24.s;
                    s->f9 = buf[4];
                    if (buf[4] > 9) {
                        s->f9 = 0;
                    }
                    MI_CpuCopy8(buf + 5, s, s->f9);
                    ctx->mask |= bit;
                } else if (cmd == 4 || cmd == 6) {
                    info->fileId = Get32_020dc4f4(buf + 4);
                    info->ofs = Get32_020dc4f4(buf + 8);
                    ctx->mask |= bit;
                } else if (cmd == 8) {
                    info->fileId = ctx->u24.id = Get32_020dc4f4(buf + 4);
                    ctx->mask |= bit;
                }
            } else if (kCommandInfo_wbt[cmd].child) {
                UnkReq_020dc4f4 *p = ctx->req ? (UnkReq_020dc4f4 *)(ctx->req + 4) : NULL;
                if (p != NULL) {
                    if (cmd == 3) {
                        if (p->state == 2) {
                            *(u16 *)((u8 *)p + 0x14) = Get16_020dc4f4(buf + 4);
                            *(s16 *)((u8 *)p + 0x16) = Get16_020dc4f4(buf + 6);
                            *(s16 *)((u8 *)p + 0x18) = Get16_020dc4f4(buf + 8);
                            if (ctx->f2ec != 0) {
                                ctx->f2f2 = *(s16 *)((u8 *)p + 0x18);
                                ctx->f2f0 = *(s16 *)((u8 *)p + 0x16);
                            }
                            WBTi_CompleteCommand(ctx, cmd, aid);
                        }
                    } else if (cmd == 11) {
                        if (p->state == 10) {
                            WBTi_CompleteCommand(ctx, cmd, aid);
                        }
                    } else if (cmd == 5 || cmd == 7) {
                        if (p->state == 4 || p->state == 6) {
                            s32 ofs = Get32_020dc4f4(buf + 8);
                            u32 id = Get32_020dc4f4(buf + 4);
                            if (id == p->f14 && (bit & p->f8)) {
                                e = (UnkRecv_020dc4f4 *)((u8 *)ctx + 0xb8 + aid * 0x24);
                                if (ofs >= e->fc) {
                                    WBTi_NotifyPeerEvent(ctx, 0xf, aid, 6);
                                } else if (WBTi_StoreRecvPacket(e, ofs, ctx->f2f0, buf + 12)) {
                                    e->f14 = ofs;
                                }
                            }
                        }
                    } else if (cmd == 9) {
                        if (p->state == 4 || p->state == 6) {
                            if (p->f14 == Get32_020dc4f4(buf + 4)) {
                                WBTi_CompleteCommand(ctx, p->state == 4 ? 5 : 7, aid);
                            }
                        }
                    }
                }
            } else {
                WBTi_NotifyPeerEvent(ctx, 0xf, aid, 3);
            }
        }
    }
    if ((ctx->mask & bit) && cmd != 4 && cmd != 6) {
        WBTi_NotifyPeerEvent(ctx, cmd, aid, 0);
    }
}

#pragma thumb reset
