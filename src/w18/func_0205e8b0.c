// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/blkheap.h>

#pragma thumb on

struct UnkInfo_0205e8b0 {
    W18Blk *blk;
    u8 *data;
    u32 f8;
    u32 size;
    u8 used;
    u8 f11;
    char *name;
    u32 f18;
    u32 f1c;
    u32 f20;
};

struct UnkVisitor_0205e8b0 {
    virtual BOOL v0(UnkInfo_0205e8b0 *info);
};

extern "C" {

extern char data_0210a4fc[];
extern char data_0210a50c[];

void func_020e2a38(char *buf, const char *fmt, ...);

BOOL func_0205e8b0(W18BlkHeap *h, UnkVisitor_0205e8b0 *v) {
    char buf[0x400];
    UnkInfo_0205e8b0 info;
    W18Blk *b;
    for (b = h->sentinel->next; b != h->sentinel; b = b->next) {
        info.blk = b;
        info.data = (u8 *)b + 8;
        info.f8 = 0;
        info.size = (u32)b->next - (u32)info.data;
        info.f11 = 0;
        info.name = buf;
        info.f18 = 0;
        info.f1c = 0;
        info.f20 = 0;
        if (b->prev & 1) {
            info.used = 0;
            func_020e2a38(buf, data_0210a4fc, b, (u32)b->next - (u32)info.data);
            if (!v->v0(&info)) {
                return FALSE;
            }
        } else {
            info.used = 1;
            func_020e2a38(buf, data_0210a50c, b, (u32)b->next - (u32)info.data);
            if (!v->v0(&info)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

}

#pragma thumb reset
