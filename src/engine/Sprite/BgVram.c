#include <nitro/types.h>
#include "engine/Sprite/BgVram.h"

#pragma thumb on

void BgVramHeap_Init(BgVramHeap *p, s32 a) {
    u32 i;
    p->size = a;
    p->blockCount = 1;
    p->usedSize = 0;
    p->blocks[0].size = a;
    p->blocks[0].address = 0;
    p->blocks[0].isUsed = 0;
    p->blocks[0].isValid = 1;
    for (i = 1; i < 16; i++) {
        p->blocks[i].address = 0;
        p->blocks[i].isUsed = 0;
        p->blocks[i].size = 0;
        p->blocks[i].isValid = 0;
    }
}

u32 BgVramHeap_AllocChar(BgVramHeap *m, u32 size) {
    u32 i;
    u32 j;
    u32 pad;
    u32 result;
    BgVramBlock tmp;

    size = (size + 0x7ff) & 0xfffff800;
    result = 0;
    for (i = 0; i < m->blockCount; i++) {
        pad = 0x4000 - (m->blocks[i].address & 0x3fff);
        if (pad == 0x4000) pad = 0;
        if (m->blocks[i].isUsed == 0 && m->blocks[i].size >= size + pad) {
            tmp = m->blocks[i];
            if (m->blocks[i].size == size + pad) {
                m->blocks[i].isUsed = 1;
                m->blocks[i].address += pad;
                m->blocks[i].size = m->blocks[i].size - pad;
            } else {
                for (j = m->blockCount; j > i; j--) {
                    m->blocks[j].address = m->blocks[j - 1].address;
                    m->blocks[j].size = m->blocks[j - 1].size;
                    m->blocks[j].isUsed = m->blocks[j - 1].isUsed;
                    m->blocks[j].isValid = m->blocks[j - 1].isValid;
                }
                m->blockCount++;
                m->blocks[(u32)(i + 1)].isValid = 1;
                m->blocks[(u32)(i + 1)].size = tmp.size - (size + pad);
                m->blocks[(u32)(i + 1)].address = size + (pad + m->blocks[i].address);
                m->blocks[(u32)(i + 1)].isUsed = 0;
                m->blocks[i].isUsed = 1;
                m->blocks[i].address += pad;
                m->blocks[i].size = size;
            }
            result = m->blocks[i].address >> 14;
            if (pad != 0) {
                for (j = m->blockCount; j > i; j--) {
                    m->blocks[j].address = m->blocks[j - 1].address;
                    m->blocks[j].size = m->blocks[j - 1].size;
                    m->blocks[j].isUsed = m->blocks[j - 1].isUsed;
                    m->blocks[j].isValid = m->blocks[j - 1].isValid;
                }
                m->blockCount++;
                m->blocks[i].address = tmp.address;
                m->blocks[i].isUsed = 0;
                m->blocks[i].size = pad;
                m->blocks[i].isValid = 1;
            }
            m->usedSize += size;
            break;
        }
    }
    for (i = 0; m->blocks[i].isValid == 1; i++) {
        if (m->blocks[i].isUsed == 0 && m->blocks[i + 1].isValid == 1 && m->blocks[i + 1].isUsed == 0) {
            m->blocks[i].size += m->blocks[i + 1].size;
            for (j = i + 1; j < m->blockCount - 1; j++) {
                m->blocks[j].address = m->blocks[j + 1].address;
                m->blocks[j].size = m->blocks[j + 1].size;
                m->blocks[j].isUsed = m->blocks[j + 1].isUsed;
                m->blocks[j].isValid = m->blocks[j + 1].isValid;
            }
            m->blocks[j].isValid = 0;
            m->blocks[j].address = 0;
            m->blocks[j].isUsed = 0;
            m->blocks[j].size = 0;
            i--;
            m->blockCount--;
        }
    }
    return result;
}

u32 BgVramHeap_AllocScreen(BgVramHeap *p, u32 size)
{
    u32 ret;
    u32 i;
    u32 j;

    size = (size + 0x7ff) & ~0x7ff;
    ret = 0;
    for (i = 0; i < p->blockCount; i++) {
        BgVramBlock *b = &p->blocks[i];
        if (b->isUsed == 0 && b->size >= size) {
            BgVramBlock tmp = *b;
            if (size == p->blocks[i].size) {
                b->isUsed = 1;
                ret = b->address >> 11;
            } else {
                for (j = p->blockCount; j > i; j--) {
                    p->blocks[j].address = p->blocks[j - 1].address;
                    p->blocks[j].size = p->blocks[j - 1].size;
                    p->blocks[j].isUsed = p->blocks[j - 1].isUsed;
                    p->blocks[j].isValid = p->blocks[j - 1].isValid;
                }
                p->blockCount++;
                p->blocks[(u32)(i + 1)].isValid = 1;
                p->blocks[(u32)(i + 1)].size = tmp.size - size;
                p->blocks[(u32)(i + 1)].address = size + p->blocks[i].address;
                p->blocks[(u32)(i + 1)].isUsed = 0;
                p->blocks[i].isUsed = 1;
                p->blocks[i].size = size;
                ret = p->blocks[i].address >> 11;
            }
            p->usedSize += size;
            break;
        }
    }
    return ret;
}

void BgVram_Init(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        ((s32 (*)())BgVramHeap_Init)(((u8 *)&sBgVramMain));
    }
    if ((2 & (s32)p0) != 0) {
        ((s32 (*)())BgVramHeap_Init)(((u8 *)&sBgVramSub), p1);
    }
}

void BgVram_AllocChar(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        ((s32 (*)())BgVramHeap_AllocChar)(((u8 *)&sBgVramMain), p1, 1);
        return;
    }
    ((s32 (*)())BgVramHeap_AllocChar)(((u8 *)&sBgVramSub));
}

void BgVram_AllocScreen(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        ((s32 (*)())BgVramHeap_AllocScreen)(((u8 *)&sBgVramMain), p1, 1);
        return;
    }
    ((s32 (*)())BgVramHeap_AllocScreen)(((u8 *)&sBgVramSub));
}

#pragma thumb reset

