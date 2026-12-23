#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 addr;
    u32 size;
    u32 used;
    u32 valid;
} UnkEnt_0203d6f0;

typedef struct {
    UnkEnt_0203d6f0 e[16];
    u32 count;
    u32 pad104;
    u32 total;
} UnkStruct_0203d6f0;

u32 BgVramHeap_AllocChar(UnkStruct_0203d6f0 *m, u32 size) {
    u32 i;
    u32 j;
    u32 pad;
    u32 result;
    UnkEnt_0203d6f0 tmp;

    size = (size + 0x7ff) & 0xfffff800;
    result = 0;
    for (i = 0; i < m->count; i++) {
        pad = 0x4000 - (m->e[i].addr & 0x3fff);
        if (pad == 0x4000) pad = 0;
        if (m->e[i].used == 0 && m->e[i].size >= size + pad) {
            tmp = m->e[i];
            if (m->e[i].size == size + pad) {
                m->e[i].used = 1;
                m->e[i].addr += pad;
                m->e[i].size = m->e[i].size - pad;
            } else {
                for (j = m->count; j > i; j--) {
                    m->e[j].addr = m->e[j - 1].addr;
                    m->e[j].size = m->e[j - 1].size;
                    m->e[j].used = m->e[j - 1].used;
                    m->e[j].valid = m->e[j - 1].valid;
                }
                m->count++;
                m->e[(u32)(i + 1)].valid = 1;
                m->e[(u32)(i + 1)].size = tmp.size - (size + pad);
                m->e[(u32)(i + 1)].addr = size + (pad + m->e[i].addr);
                m->e[(u32)(i + 1)].used = 0;
                m->e[i].used = 1;
                m->e[i].addr += pad;
                m->e[i].size = size;
            }
            result = m->e[i].addr >> 14;
            if (pad != 0) {
                for (j = m->count; j > i; j--) {
                    m->e[j].addr = m->e[j - 1].addr;
                    m->e[j].size = m->e[j - 1].size;
                    m->e[j].used = m->e[j - 1].used;
                    m->e[j].valid = m->e[j - 1].valid;
                }
                m->count++;
                m->e[i].addr = tmp.addr;
                m->e[i].used = 0;
                m->e[i].size = pad;
                m->e[i].valid = 1;
            }
            m->total += size;
            break;
        }
    }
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
    return result;
}

#pragma thumb reset
