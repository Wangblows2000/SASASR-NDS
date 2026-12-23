#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 off;
    u32 len;
    u32 pad;
} UnkStruct_020bb70c_Seg;

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x48 - 9];
    u32 size;
    u8 *buf;
    u32 count;
    u8 pad54[0x70 - 0x54];
    UnkStruct_020bb70c_Seg seg[4];
} UnkStruct_020bb70c;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MI_CpuMove(const void *src, void *dst, u32 n);
void MI_CpuFill8(void *dst, u32 v, u32 n);
void OS_Terminate(void);
void tck_send_ack(UnkStruct_020bb70c *s, u32 a);

void CPSi_SocConsumeRaw(u32 n, UnkStruct_020bb70c *s) {
    u32 e = OS_DisableInterrupts();
    u32 cnt = s->count;
    BOOL full = FALSE;
    u32 first;
    if (cnt == s->size && n != 0) full = TRUE;
    if (n >= cnt) {
        s->count = 0;
    } else {
        s->count = cnt - n;
        MI_CpuMove(s->buf + n, s->buf, cnt - n);
    }
    first = s->seg[0].off;
    if (first != 0) {
        u32 d = cnt - s->count;
        if (d != 0) {
            int i;
            for (i = 0; i < 4 && s->seg[i].off != 0; i++) {
            }
            if (first > d) {
                u8 *p;
                i--;
                p = s->buf + first;
                MI_CpuMove(p, p - d, s->seg[i].off + s->seg[i].len - first);
                for (i = 0; i < 4 && s->seg[i].off != 0; i++) {
                    s->seg[i].off -= d;
                }
            } else {
                MI_CpuFill8(s->seg, 0, 0x30);
                OS_Terminate();
            }
        }
    }
    OS_RestoreInterrupts(e);
    if (s->state != 10 && s->state != 11 && (s->count == 0 || full)) {
        tck_send_ack(s, 0);
    }
}

#pragma thumb reset
