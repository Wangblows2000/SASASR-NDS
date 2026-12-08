#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 count;
    s32 pulled;
    BOOL (*cb)(void);
} UnkStruct_02129240;

extern UnkStruct_02129240 data_02129240;
void func_020c974c(u32 a, u32 b);
void func_020ca530(void);
void func_020d86f4(void);

void func_020ca4d0(u32 tag, u32 data) {
    u32 cmd = data & 0x3f;
    if (cmd == 0x11) {
        if (data_02129240.pulled == 0) {
            BOOL r = TRUE;
            data_02129240.pulled = r;
            func_020c974c(1, 0);
            if (data_02129240.cb != 0) {
                r = data_02129240.cb();
            }
            if (r) {
                func_020ca530();
            }
        }
    } else if (cmd == 2) {
        data_02129240.count++;
        data_02129240.pulled = 0;
        func_020c974c(2, 0);
    } else {
        func_020d86f4();
    }
}

#pragma thumb reset
