#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 type;
} UnkDesc_020a1238;

typedef struct {
    UnkDesc_020a1238 *desc;     /* 0x00 */
    s32 size;                   /* 0x04 */
    void *file;                 /* 0x08 */
    s32 len;                    /* 0x0c */
} UnkPart_020a1238;

s32 func_020e1038(void *f, s32 off, s32 whence);
s32 func_020e0e7c(void *f);
void func_020e10fc(void *f);

BOOL func_020a1238(UnkPart_020a1238 *p) {
    s32 type = p->desc->type;
    p->size = -1;
    if (type != 0) {
        if (type == 1) {
            if (p->file == 0) {
                return FALSE;
            }
            if (func_020e1038(p->file, 0, 2) != 0) {
                return FALSE;
            }
            p->len = func_020e0e7c(p->file);
            if (p->len == -1) {
                return FALSE;
            }
            func_020e10fc(p->file);
        } else if (type != 2 && type != 3) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
