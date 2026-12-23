// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkBlk_0205e744 {
    UnkBlk_0205e744 *next;
    u32 prev;
    UnkBlk_0205e744 *nextFree;
    UnkBlk_0205e744 *prevFree;
};

struct UnkHeap_0205e744 {
    u8 pad0[0x10];
    UnkBlk_0205e744 *sent;
    u8 *base;
    u32 size;
};

extern "C" {

extern char data_0210a4f4[];

void func_020e2938(const char *fmt, ...);

static inline u32 BlkSize_0205e744(UnkBlk_0205e744 *b) {
    return (u8 *)b->next - (u8 *)b;
}

static inline BOOL IsUsed_0205e744(UnkBlk_0205e744 *b) {
    if (b->prev & 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL func_0205e744(UnkHeap_0205e744 *h) {
    UnkBlk_0205e744 *n;
    UnkBlk_0205e744 *pb;
    UnkBlk_0205e744 *prevFree;
    u8 *end;
    u32 size;
    u32 total;
    UnkBlk_0205e744 *b;
    UnkBlk_0205e744 *fr;
    UnkBlk_0205e744 *sent;
    sent = h->sent;
    b = sent->next;
    fr = sent->nextFree;
    pb = sent;
    prevFree = sent;
    total = 0;
    size = h->size;
    end = h->base + size - 8;
    for (; b != sent; pb = b, b = n) {
        u32 sz;
        u32 prev;
        n = b->next;
        sz = BlkSize_0205e744(b);
        total += sz;
        if (n != sent) {
            if ((u32)n < *(u32 *)((u8 *)h + 0x14) || (u8 *)n > end) {
                func_020e2938(data_0210a4f4);
                return FALSE;
            }
            if (n < b) {
                func_020e2938(data_0210a4f4);
                return FALSE;
            }
            if ((u32)n - (u32)b != sz) {
                func_020e2938(data_0210a4f4);
                return FALSE;
            }
        }
        prev = b->prev;
        if ((prev & ~1) != (u32)pb) {
            func_020e2938(data_0210a4f4);
            return FALSE;
        }
        if (fr != sent && b > fr) {
            func_020e2938(data_0210a4f4);
            return FALSE;
        }
        if (b == fr) {
            if (!IsUsed_0205e744(fr)) {
                func_020e2938(data_0210a4f4);
                return FALSE;
            }
            if (fr->prevFree != prevFree) {
                func_020e2938(data_0210a4f4);
                return FALSE;
            }
            prevFree = fr;
            fr = fr->nextFree;
        } else if (prev & 1) {
            func_020e2938(data_0210a4f4);
            return FALSE;
        }
    }
    if ((u32)pb != (sent->prev & ~1)) {
        func_020e2938(data_0210a4f4);
        return FALSE;
    }
    if (prevFree != sent->prevFree) {
        func_020e2938(data_0210a4f4);
        return FALSE;
    }
    if (total != size) {
        func_020e2938(data_0210a4f4);
        return FALSE;
    }
    return TRUE;
}

}

#pragma thumb reset
