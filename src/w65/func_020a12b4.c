#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

typedef struct UnkForm_020a12b4 {
    W33Arr *list;       /* 0x00 */
    s32 unk4;           /* 0x04 */
    s32 unk8;           /* 0x08 */
    u8 padC[4];
    s32 unk10;          /* 0x10 */
} UnkForm_020a12b4;

typedef struct UnkEnt_020a12b4 {
    void *item;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} UnkEnt_020a12b4;

typedef struct UnkStruct_020a12b4 {
    u8 pad0[0x160];
    UnkForm_020a12b4 *form; /* 0x160 */
    W33Arr *ents;           /* 0x164 */
    s32 unk168;             /* 0x168 */
    s32 unk16C;             /* 0x16c */
    s32 unk170;             /* 0x170 */
    s32 unk174;             /* 0x174 */
    s32 unk178;             /* 0x178 */
    s32 unk17C;             /* 0x17c */
    s32 unk180;             /* 0x180 */
} UnkStruct_020a12b4;

BOOL func_020a1238(UnkEnt_020a12b4 *e);
void func_020a1294(void *e);
void func_0209ae30(W33Arr *a);
s32 func_020a1214(UnkStruct_020a12b4 *c);

BOOL func_020a12b4(UnkStruct_020a12b4 *c) {
    UnkForm_020a12b4 *form = c->form;
    s32 i;
    s32 n;
    if (form == NULL) {
        return FALSE;
    }
    i = 0;
    c->unk168 = 0;
    c->unk16C = 0;
    c->unk170 = 0;
    c->unk180 = 0;
    c->unk174 = form->unk4;
    c->unk178 = form->unk8;
    n = func_0209ae5c(form->list);
    c->ents = func_0209adf8(0x10, n, NULL);
    if (c->ents == NULL) {
        return i;
    }
    for (; i < n; i++) {
        void *item = func_0209ae60(c->form->list, i);
        UnkEnt_020a12b4 e = {0};
        e.item = item;
        if (!func_020a1238(&e)) {
            for (i--; i >= 0; i--) {
                func_020a1294(func_0209ae60(c->ents, i));
            }
            func_0209ae30(c->ents);
            c->ents = NULL;
            return FALSE;
        }
        func_0209ae78(c->ents, &e);
    }
    c->unk170 = func_020a1214(c);
    if (c->form->unk10 == 1) {
        c->unk17C = TRUE;
    } else {
        c->unk17C = FALSE;
    }
    return TRUE;
}

#pragma thumb reset
