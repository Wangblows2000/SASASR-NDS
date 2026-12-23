#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    u8 *buf;
    u8 pad24[0x5c - 0x24];
    volatile u32 size;
    volatile u32 wr;
    volatile u32 rd;
} W68Cap;

extern W68Cap wfailed;
extern const u8 kSnapHeader_network[3];

void MI_CpuCopy(const void *src, void *dst, u32 n);

void put_in_buffer(const u8 *dst, const u8 *src, const u8 *hdr, u32 len, const void *extra, u32 extralen) {
    u8 *buf = wfailed.buf;
    u32 total;
    u16 rec;
    u32 end;
    if (buf == 0 || wfailed.size == 0) {
        return;
    }
    total = len + extralen;
    if (total < 8 || total > 0x5e4) {
        return;
    }
    if (hdr[0] != kSnapHeader_network[0] || hdr[1] != kSnapHeader_network[1] || hdr[2] != kSnapHeader_network[2]) {
        return;
    }
    if (hdr[6] != 8) {
        return;
    }
    if (hdr[7] != 0 && hdr[7] != 6) {
        return;
    }
    rec = (total + 9) & ~1;
    end = wfailed.wr + rec;
    if (wfailed.wr < wfailed.rd && wfailed.rd <= end) {
        return;
    }
    if (end == wfailed.size) {
        end = 0;
        if (wfailed.rd == 0) {
            return;
        }
    } else if (end > wfailed.size) {
        end = rec;
        if (wfailed.rd <= rec) {
            return;
        }
    }
    if (wfailed.wr + rec > wfailed.size) {
        if (wfailed.size - wfailed.wr >= 2) {
            *(u16 *)(buf + wfailed.wr) = 0;
        }
        wfailed.wr = 0;
    }
    *(u16 *)(wfailed.buf + wfailed.wr) = rec;
    MI_CpuCopy(src, wfailed.buf + wfailed.wr + 2, 6);
    MI_CpuCopy(dst, wfailed.buf + wfailed.wr + 8, 6);
    MI_CpuCopy(hdr + 6, wfailed.buf + wfailed.wr + 0xe, len - 6);
    if (extra != 0 && extralen != 0) {
        MI_CpuCopy(extra, wfailed.buf + wfailed.wr + 8 + len, extralen);
    }
    wfailed.wr = end;
}

#pragma thumb reset
