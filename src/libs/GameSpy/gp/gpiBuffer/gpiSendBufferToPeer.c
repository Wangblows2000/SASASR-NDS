#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *data;
    u8 pad4[4];
    s32 len;
    s32 pos;
} Buf_020a5bc8;

s32 gsUdpEngineGetPeerOutBufferFreeSpace(u32 a, u16 b);
s32 gsUdpEngineSendMessage(u32 a, u16 b, void *dst, const char *src, s32 len, s32 flag);
void memmove(void *dst, const void *src, u32 n);
void gsUdpEngineGetPeerState(u32 a, u16 b, s32 *st);

int gpiSendBufferToPeer(u8 **p, u32 a1, u16 a2, Buf_020a5bc8 *b, s32 *out, BOOL compact) {
    s32 st;
    u8 *o;
    s32 remain;
    char *data;
    s32 pos;
    s32 len;
    s32 sent;
    s32 done;
    u32 n;
    o = *p;
    data = b->data;
    sent = 0;
    done = 0;
    len = b->len;
    pos = b->pos;
    remain = len - pos;
    if (remain == 0)
        return sent;
    if (remain <= gsUdpEngineGetPeerOutBufferFreeSpace(a1, a2) - 0x17) {
        gsUdpEngineSendMessage(a1, a2, o + 0x220, data + pos, remain, 1);
        done = remain;
        remain = 0;
    } else {
        do {
            n = gsUdpEngineGetPeerOutBufferFreeSpace(a1, a2) - 0x17;
            if (n <= 0x17)
                break;
            if (gsUdpEngineSendMessage(a1, a2, o + 0x220, data + (pos + done), n, 1) == 8)
                break;
            done += n;
            remain -= n;
        } while (remain != 0);
    }
    if (compact) {
        if (done != 0) {
            memmove(data, data + done, remain + 1);
            len -= done;
        }
    } else {
        pos += done;
    }
    b->len = len;
    b->pos = pos;
    gsUdpEngineGetPeerState(a1, a2, &st);
    if (st == 3)
        *out = 1;
    else
        *out = 0;
    return 0;
}

#pragma thumb reset
