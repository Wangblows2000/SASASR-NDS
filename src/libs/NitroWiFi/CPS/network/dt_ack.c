#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *find_socket(u8 *ip, u8 *tcp);
void tcp_send_rst(u8 *ip, u8 *tcp, u32 len);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void sack_mark_newest(W41Pcb *c, s32 idx);
void sack_merge_blocks(W41Pcb *c);
void sack_compact_blocks(W41Pcb *c);
void sack_insert_block(W41Pcb *c, s32 idx);
void tck_send_ack(W41Pcb *c, s32 mode);
void tck_send_finack(W41Pcb *c);
void OS_WakeupThreadDirect(u32 t);
void OS_YieldThread(void);

void dt_ack(u8 *ip, u8 *tcp, u32 len) {
    s32 en;
    s32 i;
    W41Pcb *c;
    u8 fl;
    u32 seq;
    u32 off;
    u32 end;
    u32 e;
    u32 ack;
    BOOL full;

    c = find_socket(ip, tcp);

    if (c == 0) {
        tcp_send_rst(ip, tcp, len);
        return;
    }
    fl = tcp[13];
    ack = W41_IPADDR(tcp, 8);
    if ((s32)(ack - c->sndnxt) > 0) c->sndnxt = ack;
    seq = W41_IPADDR(tcp, 4);
    en = OS_DisableInterrupts();
    if (c->type == 4 && c->rcvnxt != seq) {
        off = c->got + seq - c->rcvnxt;
        if (c->got < off && off < c->cap) {
            if (len > c->cap - off) len = c->cap - off;
            if (len != 0) {

                for (i = 0; i < 4; i++) {
                    W41Pcb *q = (W41Pcb *)((u8 *)c + i * 12);
                    for (;;) {
                        if (q->seg[0].start == 0) {
                            MI_CpuCopy(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + off, len);
                            c->seg[i].start = off;
                            c->seg[i].len = len;
                            sack_mark_newest(c, i);
                            sack_merge_blocks(c);
                            goto done;
                        }
                        e = q->seg[0].start + q->seg[0].len;
                        if (off < q->seg[0].start && q->seg[0].start <= off + len) {
                            MI_CpuCopy(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + off, c->seg[i].start - off);
                            c->seg[i].len += c->seg[i].start - off;
                            c->seg[i].start = off;
                            sack_mark_newest(c, i);
                            sack_merge_blocks(c);
                            goto done;
                        }
                        if (off <= e && e < off + len) {
                            end = off + len - e;
                            MI_CpuCopy(tcp + ((u32)(tcp[12] & 0xf0) >> 2) + e - off, c->buf + e, end);
                            c->seg[i].len += end;
                            sack_merge_blocks(c);
                            sack_mark_newest(c, i);
                            goto done;
                        }
                        if (q->seg[0].start <= off && off + len <= e) goto done;
                        if (off >= q->seg[0].start) break;
                        sack_insert_block(c, i);
                    }
                }
            }
        }
    done:
        OS_RestoreInterrupts(en);
        tck_send_ack(c, 2);
        return;
    }
    c->f38 = W41_SWAP16(*(u16 *)(tcp + 14));
    switch (c->type) {
    case 0:
    case 2:
        OS_RestoreInterrupts(en);
        tcp_send_rst(ip, tcp, len);
        break;
    case 3:
        c->type = 4;
        if (c->state == 1) {
            c->state = 0;
            OS_WakeupThreadDirect(c->owner);
        }
        if (len == 0) {
            OS_RestoreInterrupts(en);
            break;
        }
    case 4:
        c->f40++;
        if (len > c->cap - c->got) {
            len = c->cap - c->got;
            full = FALSE;
        } else {
            full = TRUE;
        }
        if (len != 0) {
            if (c->seg[0].start != 0 && c->seg[0].start <= c->got + len) {
                if (!(fl & 1)) {
                    MI_CpuCopy(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, c->seg[0].start - c->got);
                    len = c->seg[0].start + c->seg[0].len - c->got;
                } else {
                    MI_CpuCopy(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, len);
                }
                c->seg[0].start = 0;
                sack_compact_blocks(c);
            } else {
                MI_CpuCopy(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, len);
            }
            c->got += len;
            c->rcvnxt += len;
            sack_merge_blocks(c);
            if (c->state == 2) {
                c->state = 0;
                OS_WakeupThreadDirect(c->owner);
            }
        }
        if (full && (fl & 1)) {
            c->rcvnxt++;
            c->type = 6;
            OS_RestoreInterrupts(en);
            tck_send_finack(c);
            if (len == 0 && c->state == 2) {
                c->state = 0;
                OS_WakeupThreadDirect(c->owner);
            }
        } else {
            OS_RestoreInterrupts(en);
            if (len != 0) tck_send_ack(c, 0);
        }
        break;
    case 7:
    case 8:
        if (fl & 1) {
            c->rcvnxt += len + 1;
            OS_RestoreInterrupts(en);
            tck_send_ack(c, 2);
            c->type = 0;
            if (c->state == 2) {
                c->state = 0;
                OS_WakeupThreadDirect(c->owner);
            }
        } else {
            c->type = 8;
            OS_RestoreInterrupts(en);
            if (len != 0) {
                c->rcvnxt += len;
                tck_send_ack(c, 2);
            }
        }
        break;
    case 6:
    case 9:
        c->type = 0;
        OS_RestoreInterrupts(en);
        if (c->state == 2) {
            c->state = 0;
            OS_WakeupThreadDirect(c->owner);
        }
        break;
    default:
        OS_RestoreInterrupts(en);
        if (fl & 1) c->rcvnxt++;
        tck_send_ack(c, 2);
        break;
    }
    OS_YieldThread();
}

#pragma thumb reset
