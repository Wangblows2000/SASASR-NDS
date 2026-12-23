#include <nitro/types.h>

#pragma thumb on

typedef struct UnkItem_020a1738 {
    u8 pad0[8];
    const char *data;   /* 0x08 */
    s32 len;            /* 0x0c */
} UnkItem_020a1738;

typedef struct UnkMem_020a1738 {
    UnkItem_020a1738 *it;   /* 0x00 */
    s32 pos;                /* 0x04 */
} UnkMem_020a1738;

typedef struct UnkForm_020a1738 {
    u8 pad0[0x14];
    s32 unk14;          /* 0x14 */
} UnkForm_020a1738;

typedef struct UnkStruct_020a1738 {
    u8 pad0[0x160];
    UnkForm_020a1738 *form;     /* 0x160 */
    u8 pad164[0x194 - 0x164];
    s32 unk194;                 /* 0x194 */
} UnkStruct_020a1738;

s32 ghiDoSend(UnkStruct_020a1738 *c, const char *s, s32 n);
BOOL ghiTrySendThenBuffer(UnkStruct_020a1738 *c, const char *s, s32 n);

s32 ghiPostFileMemoryStateDoPosting(UnkMem_020a1738 *m, UnkStruct_020a1738 *c) {
    UnkItem_020a1738 *it = m->it;
    s32 len = it->len;
    s32 pos;
    s32 r;
    s32 n;
    BOOL ok;
    if (len == 0) {
        return 1;
    }
    if (c->unk194 == 0) {
        do {
            pos = m->pos;
            r = ghiDoSend(c, it->data + pos, len - pos);
            if (r == -1) {
                return 0;
            }
            m->pos += r;
            it = m->it;
            len = it->len;
            if (len == m->pos) {
                if (c->form->unk14 != 0) {
                    char pad[3] = {0, 0, 0};
                    s32 padLen = 4 - it->len % 4;
                    if (padLen != 4 && padLen > 0 && !ghiTrySendThenBuffer(c, pad, padLen)) {
                        return 0;
                    }
                }
                return 1;
            }
        } while (r != 0);
        return 2;
    }
    do {
        pos = m->pos;
        n = len - pos;
        if (n >= 0x3f01) {
            n = 0x3f01;
        }
        ok = ghiTrySendThenBuffer(c, it->data + pos, n);
        if (!ok) {
            return 0;
        }
        m->pos += n;
        it = m->it;
        len = it->len;
        if (len == m->pos) {
            if (c->form->unk14 != 0) {
                char pad[3] = {0, 0, 0};
                s32 padLen = 4 - it->len % 4;
                if (padLen != 4 && padLen > 0 && !ghiTrySendThenBuffer(c, pad, padLen)) {
                    return 0;
                }
            }
            return 1;
        }
    } while (ok == 1);
    return 2;
}

#pragma thumb reset
