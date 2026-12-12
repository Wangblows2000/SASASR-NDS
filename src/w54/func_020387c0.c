#include <nitro/types.h>

typedef struct {
    fx32 m[3][3];
} Mtx33_020387c0;

typedef struct {
    u32 f0;
    Mtx33_020387c0 mtx;
    u8 pad28[0x48 - 0x28];
} Elem_020387c0;

typedef struct {
    u8 pad0[8];
    s32 count;              /* 0x008 */
    u8 padc[0x430 - 0xc];
    u32 mask1;              /* 0x430 */
    u32 mask2;              /* 0x434 */
    u8 pad438[0x4b8 - 0x438];
    s32 numElems;           /* 0x4b8 */
    u32 words[1];           /* 0x4bc */
} UnkStruct_020387c0_20;

typedef struct {
    u8 pad0[0xc];
    u8 dirty;   /* 0x0c */
    u8 useCam;  /* 0x0d */
    u8 padE[0x20 - 0xe];
    UnkStruct_020387c0_20 *data; /* 0x20 */
} UnkStruct_020387c0;

extern u8 data_027e0124[];
extern Mtx33_020387c0 data_01ffff48;
extern Mtx33_020387c0 data_01ffff6c;

void func_020cc6cc(const void *src, Mtx33_020387c0 *dst);
void func_01ffeb98(const Mtx33_020387c0 *a, const Mtx33_020387c0 *b, Mtx33_020387c0 *ab);
void func_020d752c(Elem_020387c0 *elems, s32 n);
void func_020c60ac(Elem_020387c0 *elems, s32 n);

#pragma thumb on

void func_020387c0(UnkStruct_020387c0 *p)
{
    Mtx33_020387c0 m1;
    Mtx33_020387c0 cam1;
    Mtx33_020387c0 m2;
    Mtx33_020387c0 cam2;
    s32 i;

    if (p->data->mask1 != 0) {
        if (p->useCam) {
            func_020cc6cc(data_027e0124, &cam1);
            func_01ffeb98(&data_01ffff48, &cam1, &m1);
        } else {
            m1 = data_01ffff48;
        }
        for (i = 0; i < p->data->count; i++) {
            if ((1 << i) & p->data->mask1) {
                *(Mtx33_020387c0 *)&p->data->words[i * 18 + 1] = m1;
            }
        }
        p->dirty = 1;
    }
    if (p->data->mask2 != 0) {
        if (p->useCam) {
            func_020cc6cc(data_027e0124, &cam2);
            func_01ffeb98(&data_01ffff6c, &cam2, &m2);
        } else {
            m2 = data_01ffff6c;
        }
        for (i = 0; i < p->data->count; i++) {
            if ((1 << i) & p->data->mask2) {
                *(Mtx33_020387c0 *)&p->data->words[i * 18 + 1] = m2;
            }
        }
        p->dirty = 1;
    }
    if (p->dirty) {
        func_020d752c((Elem_020387c0 *)p->data->words, p->data->numElems);
        p->dirty = 0;
    }
    func_020c60ac((Elem_020387c0 *)p->data->words, p->data->numElems);
}

#pragma thumb reset
