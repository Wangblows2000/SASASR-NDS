#include <nitro/types.h>

typedef struct {
    u32 off;
    u32 size;
} UnkEnt_020dcd94;

typedef struct {
    u32 magic;              /* 0x00 */
    u8 *data;               /* 0x04 */
    u32 limit;              /* 0x08 */
    UnkEnt_020dcd94 ent[4]; /* 0x0c */
} UnkStruct_020dcd94;

void func_020d86f4(void);

#pragma thumb on

static inline u32 Read32_020dcd94(u8 *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

void func_020dcd94(UnkStruct_020dcd94 *s) {
    u8 *d = s->data;
    u32 off = 0;
    int i;
    s->magic = Read32_020dcd94(d + off);
    off += 4;
    for (i = 0; i < 4; i++) {
        u32 size = Read32_020dcd94(d + off);
        off += 4;
        s->ent[i].off = off;
        s->ent[i].size = size;
        off += (size + 0x1f) & ~0x1f;
        if (off > s->limit) {
            func_020d86f4();
        }
    }
}

#pragma thumb reset
