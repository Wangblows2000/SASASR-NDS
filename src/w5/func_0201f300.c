#include <nitro/types.h>
typedef struct {
    void *units[12];
    void *res[0x15];
} UnkStruct_0201f300;
extern void *data_021145c4;
void func_020051b0(void *a, void *b);

#pragma thumb on
UnkStruct_0201f300 *func_0201f300(UnkStruct_0201f300 *p) {
    int i;
    for (i = 0; i < 0x15; i++) {
        if (p->res[i] != NULL) {
            func_020051b0(data_021145c4, p->res[i]);
        }
    }
    return p;
}
#pragma thumb reset
