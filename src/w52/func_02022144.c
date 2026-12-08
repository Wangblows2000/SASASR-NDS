#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1a];
    u16 f1a_lo : 13;
    u16 f1a : 3;
    s32 f1c;
} UnkNode_02022144;

typedef struct {
    UnkNode_02022144 *nodes;
} UnkList_02022144;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
} UnkEnt_02022144;

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[4];
    UnkEnt_02022144 *f14[0x1a4 - 0x14 >> 2];
    u8 f1a4[0x214 - 0x1a4];
    s32 f214;
    u8 pad218[0x22c - 0x218];
    s32 f22c;
} UnkObj_02022144;

extern u8 *data_027e0070;
extern u8 *data_027e006c;
s32 func_02033cbc(u8 *, s32);
s32 func_02022270(UnkObj_02022144 *, s32);
void func_020076bc(void *);
void func_020076fc(void *);
void func_0200773c(void *);
void func_0200777c(void *);
void func_0205e118(u32, s32, s32);

#define NODES_02022144(g) ((*(UnkList_02022144 **)((g) + 0x2658))->nodes)

void func_02022144(UnkObj_02022144 *o, s32 n) {
    u8 *g = data_027e0070;
    u32 c = NODES_02022144(g)[n].f1a;
    s32 m;
    s32 k;

    while (n != 0) {
        m = func_02033cbc(g, n);
        if (c != NODES_02022144(g)[m].f1a) {
            break;
        }
        n = m;
    }
    k = func_02022270(o, n);
    if (k == o->f22c) {
        return;
    }
    if (k == 4) {
        UnkNode_02022144 *nodes = NODES_02022144(data_027e0070);
        s32 d = nodes[n].f1c;
        s32 cnt = o->fc;
        s32 i;
        for (i = 0; i < cnt; i++) {
            if (nodes[o->f14[i]->f50].f1c >= d) {
                for (o->f214 = i; o->f214 < o->fc; o->f214++) {
                    if (func_02022270(o, o->f14[o->f214]->f50) != 4) {
                        break;
                    }
                    if (o->f1a4[o->f214] == 0) {
                        break;
                    }
                }
                break;
            }
        }
    }
    o->f22c = k;
    if (k == 1) {
        func_020076bc(*(void **)(data_027e006c + 0x4c));
    } else if (k == 3) {
        func_020076fc(*(void **)(data_027e006c + 0x4c));
    } else if (k == 2) {
        func_0200773c(*(void **)(data_027e006c + 0x4c));
    } else {
        func_0200777c(*(void **)(data_027e006c + 0x4c));
    }
    func_0205e118(0xa85584dd, 0, 0);
}

#pragma thumb reset
