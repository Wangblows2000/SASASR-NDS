// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

typedef struct {
    u16 x, y, z, pad;
    u32 tex;
    u16 col, pad2;
} UnkStruct_020691d8;

typedef struct {
    u32 a, b, c;
    u32 id;
} UnkStruct_0211bb34;

extern const void *data_0210af7c;
extern UnkStruct_0211bb34 data_0211bb34;

void func_02069850(u32 a, u32 *buf, u16 *cnt);
void func_020d752c(void *p, u32 size);

#define GXFIFO (*(vu32 *)0x04000400)
/* write one word to the geometry FIFO and append it to the display list */
#define EMIT(v) do { GXFIFO = (v); buf[(*cnt)++] = (v); } while (0)
/* same, for the colour command: the opcode goes through a local */
#define EMIT_COLOR(v) do { u32 op = 0x20; GXFIFO = op; buf[(*cnt)++] = op; EMIT(v); } while (0)

#pragma opt_dead_assignments off
#pragma always_inline on
static inline void emit0(UnkStruct_020691d8 *v, u32 alpha, u32 *buf, u16 *cnt) {
    data_0210af7c = NULL;
    EMIT(0x2a);
    EMIT(0x60000000);
    EMIT(0x2b);
    EMIT(0);
    EMIT(0x29);
    EMIT(0x80c0 | (data_0211bb34.id << 24) | ((alpha << 26) >> 10));
    EMIT(0x40);
    EMIT(1);
    EMIT_COLOR(v[0].col);
    EMIT(0x23);
    EMIT(v[0].x | (v[0].y << 16));
    EMIT(v[0].z);
    EMIT_COLOR(v[1].col);
    EMIT(0x25);
    EMIT(v[1].x | (v[1].y << 16));
    EMIT_COLOR(v[2].col);
    EMIT(0x25);
    EMIT(v[2].x | (v[2].y << 16));
    EMIT_COLOR(v[3].col);
    EMIT(0x25);
    EMIT(v[3].x | (v[3].y << 16));
    EMIT(0x41);
}

static inline void emit1(UnkStruct_020691d8 *v, u32 alpha, u32 *buf, u16 *cnt) {
    EMIT(0x29);
    EMIT(0x80c0 | (data_0211bb34.id << 24) | ((alpha << 26) >> 10));
    EMIT(0x40);
    EMIT(1);
    EMIT(0x22);
    EMIT(v[0].tex);
    EMIT_COLOR(v[0].col);
    EMIT(0x23);
    EMIT(v[0].x | (v[0].y << 16));
    EMIT(v[0].z);
    EMIT(0x22);
    EMIT(v[1].tex);
    EMIT(0x25);
    EMIT(v[1].x | (v[1].y << 16));
    EMIT(0x22);
    EMIT(v[2].tex);
    EMIT(0x25);
    EMIT(v[2].x | (v[2].y << 16));
    EMIT(0x22);
    EMIT(v[3].tex);
    EMIT(0x25);
    EMIT(v[3].x | (v[3].y << 16));
    EMIT(0x41);
}

void func_020691d8(UnkStruct_020691d8 *v, u32 alpha, int mode, u32 arg, u32 *buf, u16 *cnt) {
    u16 lcnt;
    u32 lbuf[32];
    u16 start;

    lcnt = 0;
    if (buf == NULL) {
        buf = lbuf;
        cnt = &lcnt;
        lcnt = 0;
    }
    if (alpha == 0)
        goto end;
    start = *cnt;
    switch (mode) {
    case 0:
        emit0(v, alpha, buf, cnt);
        break;
    case 1:
    case 2:
        func_02069850(arg, buf, cnt);
        emit1(v, alpha, buf, cnt);
        break;
    }
    if (*cnt != start)
        func_020d752c(buf + start, (*cnt - start) * 4);
end:;
}
