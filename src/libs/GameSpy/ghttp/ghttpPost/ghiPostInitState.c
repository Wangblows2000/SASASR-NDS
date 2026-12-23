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

BOOL ghiPostStateInit(UnkEnt_020a12b4 *e);
void ghiPostStateCleanup(void *e);
void ArrayFree(W33Arr *a);
s32 ghiPostGetContentLength(UnkStruct_020a12b4 *c);

BOOL ghiPostInitState(UnkStruct_020a12b4 *c) {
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
    n = ArrayLength(form->list);
    c->ents = ArrayNew(0x10, n, NULL);
    if (c->ents == NULL) {
        return i;
    }
    for (; i < n; i++) {
        void *item = ArrayNth(c->form->list, i);
        UnkEnt_020a12b4 e = {0};
        e.item = item;
        if (!ghiPostStateInit(&e)) {
            for (i--; i >= 0; i--) {
                ghiPostStateCleanup(ArrayNth(c->ents, i));
            }
            ArrayFree(c->ents);
            c->ents = NULL;
            return FALSE;
        }
        ArrayAppend(c->ents, &e);
    }
    c->unk170 = ghiPostGetContentLength(c);
    if (c->form->unk10 == 1) {
        c->unk17C = TRUE;
    } else {
        c->unk17C = FALSE;
    }
    return TRUE;
}

#pragma thumb reset
