#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

extern u8 data_0210eee8[];
void *func_02091a04(u8 aid);
BOOL func_0209195c(void);
W33Ent *func_020999a4(s32 idx);
void *func_020758c0(s32 heap, u32 size);
void func_020758ec(s32 heap, void *p, u32 size);
void func_020e3818(void *dst, const void *src, u32 n);
void func_020d5208(const void *src, void *dst, u32 size);
s32 func_020ad644(void *p, const void *buf, s32 size, s32 flag);

void func_0209a884(u8 type, u8 aid, const void *buf, s32 size, s32 mode) {
    s32 relay = 0;
    void *p = func_02091a04(aid);
    u8 *pkt;
    if (p == NULL) {
        if (func_0209195c()) {
            return;
        }
        p = func_02091a04(func_020999a4(0)->unk16);
        if (p == NULL) {
            return;
        }
        relay = 1;
    }
    if (mode == 1 && relay == 1) {
        pkt = func_020758c0(4, size + 8);
        if (pkt == NULL) {
            return;
        }
        func_020e3818(pkt, data_0210eee8, 3);
        pkt[3] = type;
        *(u32 *)(pkt + 4) = 1 << aid;
        func_020d5208(buf, pkt + 8, size);
        func_020ad644(p, pkt, size + 8, 0);
        if (pkt != NULL) {
            func_020758ec(4, pkt, 0);
        }
        return;
    }
    func_020ad644(p, buf, size, 0);
}

#pragma thumb reset
