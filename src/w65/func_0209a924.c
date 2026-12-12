#include <nitro/types.h>
#include <w33/trans.h>
#include <w33/dwc33.h>

#pragma thumb on

extern u8 data_0210eee8[];
BOOL func_02075744(void);
BOOL func_0209195c(void);
void *func_02091a04(u8 aid);
u8 func_02091814(void);
W33Ent *func_020999a4(s32 idx);
void *func_020758c0(s32 heap, u32 size);
void func_020758ec(s32 heap, void *p, u32 size);
void func_020e3818(void *dst, const void *src, u32 n);
void func_020d5208(const void *src, void *dst, u32 size);
s32 func_020ad644(void *p, const void *buf, s32 size, s32 flag);

BOOL func_0209a924(u32 mask, const void *buf, s32 size) {
    void *p = NULL;
    W33Ent *ent;
    u8 *pkt;
    u8 i;
    if (func_02075744()) {
        return (BOOL)p;
    }
    if (func_0209195c() == 1) {
        return (BOOL)p;
    }
    if (size > data_02120d5c->maxSize - 8) {
        return (BOOL)p;
    }
    ent = func_020999a4(0);
    if (ent != NULL) {
        p = func_02091a04(ent->unk16);
    }
    if (ent == NULL || p == NULL) {
        return FALSE;
    }
    pkt = func_020758c0(4, size + 8);
    if (pkt == NULL) {
        return FALSE;
    }
    func_020e3818(pkt, data_0210eee8, 3);
    pkt[3] = func_02091814();
    *(u32 *)(pkt + 4) = mask;
    func_020d5208(buf, pkt + 8, size);
    func_020ad644(p, pkt, size + 8, 0);
    if (pkt != NULL) {
        func_020758ec(4, pkt, 0);
    }
    if (data_02120d5c->sendCb != NULL) {
        for (i = 0; i < 32; i++) {
            if ((1 << i) & mask) {
                data_02120d5c->sendCb(size, i, data_02120d5c->sendArg);
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
