#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02114fcc {
    u32 unk0;
    u32 cur;
} UnkStruct_02114fcc;

extern UnkStruct_02114fcc gDisplayState;

u32 Display_AllocTexVram(u32 size) {
    u32 cur;
    u32 end;
    if (size == 0) {
        size = 0x10;
    } else {
        size = (size + 0xf) & ~0xf;
    }
    cur = gDisplayState.cur;
    end = cur + size;
    if (end > 0x80000) return 0;
    gDisplayState.cur = end;
    return ((size >> 4) << 16) | ((cur << 13) >> 16);
}

#pragma thumb reset
