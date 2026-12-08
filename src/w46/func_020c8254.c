#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x12c];
    u8 len;
    u8 pad12d;
    u8 name[6];
    void *buf;
    u32 size;
    u8 pad13c[0x17c - 0x13c];
} UnkStruct_02127200;

extern UnkStruct_02127200 data_02127200[];
const u8 *func_020c76c0(int idx);
void *func_020c794c(void *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1);
void func_020c8808(UnkStruct_02127200 *e);
void func_020c8a10(void *, u32, u32, u32);

BOOL func_020c8254(void *heap) {
    int i;
    for (i = 0; i < 4; i++) {
        UnkStruct_02127200 *e = &data_02127200[i];
        const u8 *s = func_020c76c0(i);
        if (s != 0) {
            int j;
            e->len = s[0];
            for (j = 0; j < s[0]; j++) {
                e->name[j] = s[1 + j];
            }
            if (heap != 0) {
                u32 size = e->len << 11;
                void *buf = func_020c794c(heap, size, func_020c8a10, (u32)e, 0);
                if (buf == 0) {
                    return FALSE;
                }
                func_020c8808(e);
                e->buf = buf;
                e->size = size;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
