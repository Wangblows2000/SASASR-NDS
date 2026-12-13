#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 addr;
    u32 size;
    u32 used;
    u32 valid;
} UnkEnt_0203da48;

typedef struct {
    UnkEnt_0203da48 e[16];
    u32 count;
    u32 pad104;
    u32 total;
} UnkMgr_0203da48;

extern UnkMgr_0203da48 data_02115250;
extern UnkMgr_0203da48 data_0211535c;

static inline void Merge(UnkMgr_0203da48 *m) {
    u32 j;
    u32 i;
    for (i = 0; m->e[i].valid == 1; i++) {
        if (m->e[i].used == 0 && m->e[i + 1].valid == 1 && m->e[i + 1].used == 0) {
            m->e[i].size += m->e[i + 1].size;
            for (j = i + 1; j < m->count - 1; j++) {
                m->e[j].addr = m->e[j + 1].addr;
                m->e[j].size = m->e[j + 1].size;
                m->e[j].used = m->e[j + 1].used;
                m->e[j].valid = m->e[j + 1].valid;
            }
            m->e[j].valid = 0;
            m->e[j].addr = 0;
            m->e[j].used = 0;
            m->e[j].size = 0;
            i--;
            m->count--;
        }
    }
}

static inline void Free(UnkMgr_0203da48 *m, u32 addr) {
    u32 i;
    for (i = 0; i < m->count; i++) {
        if (m->e[i].used == 1 && (addr << 14) == m->e[i].addr) {
            m->e[i].used = 0;
            m->total -= m->e[i].size;
            break;
        }
    }
    Merge(m);
}

void func_0203da48(u32 flags, u32 addr) {
    if (flags & 1) {
        Free(&data_02115250, addr);
    }
    if (flags & 2) {
        Free(&data_0211535c, addr);
    }
}

#pragma thumb reset
