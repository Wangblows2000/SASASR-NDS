#include <nitro/types.h>

#pragma thumb on

typedef struct { char *name; } UnkStruct_020bcaf8_e;
typedef struct {
    u8 pad[0x814];
    UnkStruct_020bcaf8_e **arr; /* 0x814 */
    s32 n;                      /* 0x818 */
} UnkStruct_020bcaf8;
s32 strcmp(const char *a, const char *b);

UnkStruct_020bcaf8_e *get_rootCA(UnkStruct_020bcaf8 *o, const char *name) {
    UnkStruct_020bcaf8_e **arr;
    s32 i;
    s32 n;
    UnkStruct_020bcaf8_e *e;
    i = 0;
    n = o->n;
    if (i < n) {
        arr = o->arr;
        do {
            e = arr[i];
            if (strcmp(e->name, name) == 0) return e;
            i++;
        } while (i < n);
    }
    return 0;
}

#pragma thumb reset
