#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad[0x8]; u16 seq; } UnkStruct_02121dd8b;
extern UnkStruct_02121dd8b wfailed;
typedef struct { u8 pad[4]; u32 f4; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;
typedef struct { u8 pad[0xa]; u16 seq; u8 pad2[0x10]; s32 f1c; u8 pad3[0x38]; u8 *buf; } UnkStruct_020b9bec;
u32 calc_checksum_do(void *p, s32 len, u32 sum);
u16 invert_checksum(u16 s);
void send_ip(u16 *h, s32 len, s32 a0, s32 a1, s32 x, s32 y);

void send_ping(s32 a0, s32 a1, UnkStruct_020b9bec *p) {
    u16 *h = (u16 *)(p->buf + 0x22);
    u16 s;
    u16 id;
    h[0] = 8;
    h[2] = OSi_ThreadInfo.f4;
    h[1] = 0;
    id = wfailed.seq;
    p->seq = id;
    wfailed.seq = id + 1;
    h[3] = id;
    s = invert_checksum((u16)calc_checksum_do((void *)a0, a1, calc_checksum_do(h, 8, 0)));
    h[1] = (u16)((s >> 8) | (s << 8));
    send_ip(h, 8, a0, a1, p->f1c, 1);
}

#pragma thumb reset
