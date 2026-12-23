#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 val;
    s32 c;
    s32 res;
    u8 padc[0x18 - 0xc];
    s32 f18;
    u8 pad1c[4];
} UnkEnt_0201fecc;

typedef struct {
    u32 count;
    u8 pad4[4];
    UnkEnt_0201fecc ents[1];
} UnkSet_0201fecc;

typedef struct {
    u8 pad0[0x24];
    UnkSet_0201fecc set;
} UnkG_0201fecc;

extern u8 *data_027e006c;
extern u8 *data_027e0064;
extern u8 *data_027e0074[];
extern UnkG_0201fecc *data_02114d7c;

u8 *func_02031e34(u8 *);
void func_0201fb68(UnkSet_0201fecc *);
void func_0201fb08(UnkSet_0201fecc *);
s32 func_0201f728(u32, s32);
void func_020200d4(UnkG_0201fecc *, s32);

static inline BOOL IsMode12_0201fecc(void) {
    switch (*(s32 *)(data_027e0064 + 0xb08)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 16:
        return FALSE;
    case 12:
    case 13:
    case 14:
    case 15:
        return TRUE;
    }
    return FALSE;
}

static inline s32 GetF18_0201fecc(UnkSet_0201fecc *s, u32 i) {
    if (i < s->count) {
        return s->ents[i].f18;
    }
    return 0;
}

static inline void SetVal_0201fecc(UnkSet_0201fecc *s, u32 i, s32 v) {
    if (i < s->count) {
        s->ents[i].val = v;
    }
}

static inline BOOL IsMode15_0201fecc(void) {
    switch (*(s32 *)(data_027e0064 + 0xb08)) {
    case 15:
        return TRUE;
    }
    return FALSE;
}

/* arg is a one-byte flag: a word-sized one is spilled after the first load */
void func_0201fecc(u8 *p, u8 arg) {
    u32 n;
    UnkSet_0201fecc *s;
    u32 idx;
    u32 j;
    u32 i;
    n = *(u32 *)(data_027e006c + 0x774);
    s = &data_02114d7c->set;

    idx = GetF18_0201fecc(s, 0);
    if (IsMode12_0201fecc()) {
        u8 *e = func_02031e34(data_027e006c);
        idx = e != 0 ? *(u32 *)(e + 0x69c) : 0;
    }
    SetVal_0201fecc(s, 0, *(s32 *)(data_027e0074[idx] + 0xaa8));
    j = 1;
    for (i = 0; i < n; i++) {
        if (i != idx) {
            SetVal_0201fecc(s, j++, *(s32 *)(data_027e0074[i] + 0xaa8));
        }
    }
    if ((u32)(*(s32 *)(data_027e0064 + 0xb08) - 13) <= 1) {
        func_0201fb68(s);
    } else {
        func_0201fb08(s);
    }
    for (i = 0; i < s->count; i++) {
        s->ents[i].res = func_0201f728(s->count, s->ents[i].c);
    }
    {
        s32 v = *(s32 *)(data_027e0074[idx] + 0x7b8) >> 12;
        v += *(s32 *)(p + 0x344);
        *(s32 *)(p + 0x344) = v;
    }
    if (!IsMode15_0201fecc()) {
        func_020200d4(data_02114d7c, arg);
    }
}

#pragma thumb reset
