#include <nitro/types.h>

typedef struct {
    u8 _0[0x3c];
    u32 tab[1];
} UnkStruct_020d9b08;

void func_020d92d8(void);
void func_020d92e8(void);

#pragma thumb on
void *func_020d9b08(UnkStruct_020d9b08 *p, u32 idx) {
    u32 off;
    func_020d92d8();
    off = p->tab[idx];
    if (off != 0) {
        if (off < 0x2000000) {
            off = (u32)((u8 *)p + off);
        }
    } else {
        off = 0;
    }
    func_020d92e8();
    return (void *)off;
}
#pragma thumb reset
