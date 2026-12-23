#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *key;
    void *val;
} UnkStruct_02072cf4_e;

typedef struct {
    u8 pad[0x1a74];
    UnkStruct_02072cf4_e tab[0x20];
} UnkStruct_02072cf4;

s32 strcmp(const char *a, const char *b);

void *DWC_Http_GetResultItem(UnkStruct_02072cf4 *o, const char *name) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (o->tab[i].key == NULL) {
            break;
        }
        if (strcmp(name, o->tab[i].key) == 0) {
            return o->tab[i].val;
        }
    }
    return NULL;
}

#pragma thumb reset
