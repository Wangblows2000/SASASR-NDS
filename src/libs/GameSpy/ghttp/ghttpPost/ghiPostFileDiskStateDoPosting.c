#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStream_020a1610 {
    u8 pad0[4];
    s32 pos;            /* 0x04 */
    void *file;         /* 0x08 */
    s32 size;           /* 0x0c */
} UnkStream_020a1610;

typedef struct UnkForm_020a1610 {
    u8 pad0[0x14];
    s32 unk14;          /* 0x14 */
} UnkForm_020a1610;

typedef struct UnkStruct_020a1610 {
    u8 pad0[0x3c];
    s32 err;                    /* 0x03c */
    u8 pad40[0x120 - 0x40];
    s32 failed;                 /* 0x120 */
    u8 pad124[0x160 - 0x124];
    UnkForm_020a1610 *form;     /* 0x160 */
} UnkStruct_020a1610;

s32 fread(void *buf, s32 size, s32 n, void *file);
BOOL ghiTrySendThenBuffer(UnkStruct_020a1610 *c, const char *s, s32 n);

s32 ghiPostFileDiskStateDoPosting(UnkStream_020a1610 *st, UnkStruct_020a1610 *c) {
    char buf[0x1000];
    s32 n;
    BOOL ok;
    do {
        n = fread(buf, 1, 0x1000, st->file);
        if (n <= 0) {
            c->failed = 1;
            c->err = 14;
            return 0;
        }
        st->pos += n;
        if (st->pos > st->size) {
            c->failed = 1;
            c->err = 14;
            return 0;
        }
        ok = ghiTrySendThenBuffer(c, buf, n);
        if (!ok) {
            return 0;
        }
        if (st->pos == st->size) {
            if (c->form->unk14 != 0) {
                char pad[3] = {0, 0, 0};
                s32 padLen = 4 - st->size % 4;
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
