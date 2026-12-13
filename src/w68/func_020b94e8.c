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

extern W68Cap data_02121dd8;
extern const u8 data_02113754[3];

void func_020d5368(const void *src, void *dst, u32 n);

void func_020b94e8(const u8 *dst, const u8 *src, const u8 *hdr, u32 len, const void *extra, u32 extralen) {
    u8 *buf = data_02121dd8.buf;
    u32 total;
    u16 rec;
    u32 end;
    if (buf == 0 || data_02121dd8.size == 0) {
        return;
    }
    total = len + extralen;
    if (total < 8 || total > 0x5e4) {
        return;
    }
    if (hdr[0] != data_02113754[0] || hdr[1] != data_02113754[1] || hdr[2] != data_02113754[2]) {
        return;
    }
    if (hdr[6] != 8) {
        return;
    }
    if (hdr[7] != 0 && hdr[7] != 6) {
        return;
    }
    rec = (total + 9) & ~1;
    end = data_02121dd8.wr + rec;
    if (data_02121dd8.wr < data_02121dd8.rd && data_02121dd8.rd <= end) {
        return;
    }
    if (end == data_02121dd8.size) {
        end = 0;
        if (data_02121dd8.rd == 0) {
            return;
        }
    } else if (end > data_02121dd8.size) {
        end = rec;
        if (data_02121dd8.rd <= rec) {
            return;
        }
    }
    if (data_02121dd8.wr + rec > data_02121dd8.size) {
        if (data_02121dd8.size - data_02121dd8.wr >= 2) {
            *(u16 *)(buf + data_02121dd8.wr) = 0;
        }
        data_02121dd8.wr = 0;
    }
    *(u16 *)(data_02121dd8.buf + data_02121dd8.wr) = rec;
    func_020d5368(src, data_02121dd8.buf + data_02121dd8.wr + 2, 6);
    func_020d5368(dst, data_02121dd8.buf + data_02121dd8.wr + 8, 6);
    func_020d5368(hdr + 6, data_02121dd8.buf + data_02121dd8.wr + 0xe, len - 6);
    if (extra != 0 && extralen != 0) {
        func_020d5368(extra, data_02121dd8.buf + data_02121dd8.wr + 8 + len, extralen);
    }
    data_02121dd8.wr = end;
}

#pragma thumb reset
