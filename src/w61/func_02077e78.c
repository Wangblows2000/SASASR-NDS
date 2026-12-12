// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *(*alloc)(u32 size);
    u32 f4;
    void *buf;
    void (*free)(void *p);
} UnkStruct_0211eb40;

extern UnkStruct_0211eb40 data_0211eb40;
extern u8 data_0211eb60[];
extern u8 data_0211eb50[];

void func_020d7118(void *mq, void *msgs, s32 n);
BOOL func_020d7188(void *mq, void *msg, s32 flags);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
BOOL func_02078914(void (*cb)(void), void *buf, u32 size);
void func_02077e50(void);

s32 func_02077e78(void *(*alloc)(u32 size), void (*freefn)(void *p)) {
    s32 more = 1;
    u32 msg;
    u32 e;
    func_020d7118(data_0211eb60, data_0211eb50, 4);
    if (alloc == NULL || freefn == NULL) {
        return -1;
    }
    e = func_020d83fc();
    data_0211eb40.alloc = alloc;
    data_0211eb40.free = freefn;
    func_020d8410(e);
    data_0211eb40.buf = data_0211eb40.alloc(0x5890);
    if (data_0211eb40.buf == NULL) {
        return -1;
    }
    if (func_02078914(func_02077e50, data_0211eb40.buf, 0x5890) == 0) {
        more = 0;
    }
    while (more != 0) {
        func_020d7188(data_0211eb60, &msg, 1);
        switch (msg) {
        case 4:
        case 5:
            break;
        case 6:
            return 0;
        case 0: case 1: case 2: case 3:
        case 7: case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15:
        default:
            more = 0;
            break;
        }
    }
    data_0211eb40.free(data_0211eb40.buf);
    return -1;
}

#pragma thumb reset
