#include <nitro/types.h>

#pragma thumb on

typedef struct UnkPlayer_020c699c {
    void *handle;
    u8 pad4[0x3d - 4];
    u8 prio;
} UnkPlayer_020c699c;

typedef struct {
    u8 pad0[8];
    u16 count;
    u8 pada[0x18 - 0xa];
    u32 max;
    u8 pad1c[0x24 - 0x1c];
} UnkHeapList_020c699c;

extern UnkHeapList_020c699c data_02126808[];

void func_020c676c(UnkPlayer_020c699c **handle);
UnkPlayer_020c699c *func_020c02f0(void *list, void *obj);
void func_020c6b74(UnkPlayer_020c699c *p);
UnkPlayer_020c699c *func_020c6ba4(int prio);
void func_020c6b00(UnkHeapList_020c699c *h, UnkPlayer_020c699c *p);

UnkPlayer_020c699c *func_020c699c(UnkPlayer_020c699c **handle, int idx, int prio) {
    UnkHeapList_020c699c *h = &data_02126808[idx];
    UnkPlayer_020c699c *p;
    if (*handle != NULL) {
        func_020c676c(handle);
    }
    if (h->count >= h->max) {
        p = func_020c02f0(h, NULL);
        if (p == NULL) {
            return NULL;
        }
        if (prio < p->prio) {
            return NULL;
        }
        func_020c6b74(p);
    }
    p = func_020c6ba4(prio);
    if (p == NULL) {
        return NULL;
    }
    func_020c6b00(h, p);
    p->handle = handle;
    *handle = p;
    return p;
}

#pragma thumb reset
