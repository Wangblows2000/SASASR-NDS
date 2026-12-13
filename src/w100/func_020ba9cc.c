#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *func_020ba49c(u8 *ip, u8 *tcp);
void func_020ba628(u8 *ip, u8 *tcp, u32 len);
s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020ba8c8(W41Pcb *c, s32 idx);
void func_020ba8fc(W41Pcb *c);
void func_020ba964(W41Pcb *c);
void func_020ba994(W41Pcb *c, s32 idx);
void func_020ba5bc(W41Pcb *c, s32 mode);
void func_020ba61c(W41Pcb *c);
void func_020d6da8(u32 t);
void func_020d6df0(void);

void func_020ba9cc(u8 *ip, u8 *tcp, u32 len) {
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

    c = func_020ba49c(ip, tcp);

    if (c == 0) {
        func_020ba628(ip, tcp, len);
        return;
    }
    fl = tcp[13];
    ack = W41_IPADDR(tcp, 8);
    if ((s32)(ack - c->sndnxt) > 0) c->sndnxt = ack;
    seq = W41_IPADDR(tcp, 4);
    en = func_020d83fc();
    if (c->type == 4 && c->rcvnxt != seq) {
        off = c->got + seq - c->rcvnxt;
        if (c->got < off && off < c->cap) {
            if (len > c->cap - off) len = c->cap - off;
            if (len != 0) {

                for (i = 0; i < 4; i++) {
                    W41Pcb *q = (W41Pcb *)((u8 *)c + i * 12);
                    for (;;) {
                        if (q->seg[0].start == 0) {
                            func_020d5368(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + off, len);
                            c->seg[i].start = off;
                            c->seg[i].len = len;
                            func_020ba8c8(c, i);
                            func_020ba8fc(c);
                            goto done;
                        }
                        e = q->seg[0].start + q->seg[0].len;
                        if (off < q->seg[0].start && q->seg[0].start <= off + len) {
                            func_020d5368(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + off, c->seg[i].start - off);
                            c->seg[i].len += c->seg[i].start - off;
                            c->seg[i].start = off;
                            func_020ba8c8(c, i);
                            func_020ba8fc(c);
                            goto done;
                        }
                        if (off <= e && e < off + len) {
                            end = off + len - e;
                            func_020d5368(tcp + ((u32)(tcp[12] & 0xf0) >> 2) + e - off, c->buf + e, end);
                            c->seg[i].len += end;
                            func_020ba8fc(c);
                            func_020ba8c8(c, i);
                            goto done;
                        }
                        if (q->seg[0].start <= off && off + len <= e) goto done;
                        if (off >= q->seg[0].start) break;
                        func_020ba994(c, i);
                    }
                }
            }
        }
    done:
        func_020d8410(en);
        func_020ba5bc(c, 2);
        return;
    }
    c->f38 = W41_SWAP16(*(u16 *)(tcp + 14));
    switch (c->type) {
    case 0:
    case 2:
        func_020d8410(en);
        func_020ba628(ip, tcp, len);
        break;
    case 3:
        c->type = 4;
        if (c->state == 1) {
            c->state = 0;
            func_020d6da8(c->owner);
        }
        if (len == 0) {
            func_020d8410(en);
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
                    func_020d5368(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, c->seg[0].start - c->got);
                    len = c->seg[0].start + c->seg[0].len - c->got;
                } else {
                    func_020d5368(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, len);
                }
                c->seg[0].start = 0;
                func_020ba964(c);
            } else {
                func_020d5368(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, len);
            }
            c->got += len;
            c->rcvnxt += len;
            func_020ba8fc(c);
            if (c->state == 2) {
                c->state = 0;
                func_020d6da8(c->owner);
            }
        }
        if (full && (fl & 1)) {
            c->rcvnxt++;
            c->type = 6;
            func_020d8410(en);
            func_020ba61c(c);
            if (len == 0 && c->state == 2) {
                c->state = 0;
                func_020d6da8(c->owner);
            }
        } else {
            func_020d8410(en);
            if (len != 0) func_020ba5bc(c, 0);
        }
        break;
    case 7:
    case 8:
        if (fl & 1) {
            c->rcvnxt += len + 1;
            func_020d8410(en);
            func_020ba5bc(c, 2);
            c->type = 0;
            if (c->state == 2) {
                c->state = 0;
                func_020d6da8(c->owner);
            }
        } else {
            c->type = 8;
            func_020d8410(en);
            if (len != 0) {
                c->rcvnxt += len;
                func_020ba5bc(c, 2);
            }
        }
        break;
    case 6:
    case 9:
        c->type = 0;
        func_020d8410(en);
        if (c->state == 2) {
            c->state = 0;
            func_020d6da8(c->owner);
        }
        break;
    default:
        func_020d8410(en);
        if (fl & 1) c->rcvnxt++;
        func_020ba5bc(c, 2);
        break;
    }
    func_020d6df0();
}

#pragma thumb reset
