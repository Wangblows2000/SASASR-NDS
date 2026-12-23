// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern "C" void *Audio_Alloc(u32 size, u32 n, u32 flag);

struct UnkEnt_0205c674 {
    UnkEnt_0205c674() {}
    void *operator new(unsigned long sz) { return Audio_Alloc(sz, 1, 0); }
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    u8 f24;
    u8 pad25[3];
    void *f28;
};

struct UnkNode_0205c674 {
    UnkEnt_0205c674 *data;
    UnkNode_0205c674 *next;
};

struct UnkStruct_0205c674 {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205c674 *head;
    UnkNode_0205c674 *cur;
    UnkNode_0205c674 *prev;
    u8 padbc[0xc];
    u32 fc8;
};

#define W18_ITER_T UnkStruct_0205c674
#define W18_NODE_T UnkNode_0205c674
#define W18_DATA_T UnkEnt_0205c674
#include <w18/iterlist.h>

extern "C" {


s32 iSAL2_SounderGroup_AddEntry(UnkStruct_0205c674 *o, void *data, s32 pos) {
    UnkEnt_0205c674 *e;
    UnkNode_0205c674 *n;
    UnkNode_0205c674 *p;
    s32 i;

    if (data == NULL) {
        return 1;
    }
    e = new UnkEnt_0205c674;
    if (e == 0) {
        return 1;
    }
    e->f28 = data;
    switch (o->fc8) {
    case 3:
        e->f0 = 0;
        *(u8 *)&e->f4 = 0;
        break;
    case 1:
        e->f0 = 100;
        *(u8 *)&e->f4 = 0;
        break;
    case 0:
        e->f0 = 0;
        e->f4 = 0x3e8000;
        e->f8 = 0x7d0000;
        e->fc = 0xbb8000;
        e->f10 = 0;
        e->f14 = 0x1000;
        e->f18 = 0x1000;
        e->f1c = 0;
        e->f24 = 1;
        e->f20 = 0xbb8000 / 2;
        break;
    case 2:
    case 4:
    case 5:
        break;
    }
    if (pos == -1) {
        n = (UnkNode_0205c674 *)Audio_Alloc(8, 1, 0);
        n->data = e;
        n->next = o->head->next;
        o->head->next = n;
        o->fac++;
    } else if (pos == 0x7fffffff) {
        n = (UnkNode_0205c674 *)Audio_Alloc(8, 1, 0);
        n->data = e;
        p = o->head;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = n;
        n->next = 0;
        o->fac++;
    } else {
        i = 0;
        W18Iter_Reset(o);
        while (W18Iter_Next(o)) {
            W18Iter_Get(o);
            if (i == pos) {
                n = (UnkNode_0205c674 *)Audio_Alloc(8, 1, 0);
                n->data = e;
                if (o->cur != NULL) {
                    n->next = o->cur->next;
                    o->cur->next = n;
                } else {
                    n->next = 0;
                    o->prev->next = n;
                }
                o->fac++;
                return 0;
            }
            i++;
        }
        return 1;
    }
    return 0;
}

}

#pragma thumb reset
