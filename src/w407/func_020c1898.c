#include <nitro/types.h>

#pragma thumb on

typedef struct OamAttr {
    u16 attr[4];
} OamAttr;

typedef struct UnkStruct_0212417c {
    u16 unk0[0x80];
    OamAttr oam[0x80];
    u8 unk500[0x40];
} UnkStruct_0212417c;

typedef struct UnkStruct_020c1898 {
    u32 type;
    u16 first;
    u16 last;
    u16 unk8;
    u16 affFirst;
    u16 affLast;
    u16 unke;
    u32 unk10;
    u32 flush;
} UnkStruct_020c1898;

typedef struct { u16 a[16]; } Aff_020c1898;
typedef void (*CopyFunc)(void *src, u32 offset, u32 size);

extern UnkStruct_0212417c data_0212417c[];
extern const CopyFunc data_02113a24[];
void func_020d752c(void *p, u32 size);
void func_020cef90(void *src, u32 offset, u32 size);
void func_020cefd0(void *src, u32 offset, u32 size);

static inline void LoadOam(u32 type, u16 offs, void *src, u16 size) {
    func_020d752c(src, size);
    switch (type) {
    case 0:
        func_020cef90(src, offs, size);
        break;
    case 1:
        func_020cefd0(src, offs, size);
        break;
    }
}

static inline BOOL IsAffineValid(UnkStruct_020c1898 *p) {
    return p->unke <= p->affLast + 1 && p->affFirst <= p->affLast;
}

static inline void LoadOam2(u32 type, OamAttr *oam, u16 first, u16 num) {
    LoadOam(type, &oam[first], (u16)(first * 8), (u16)(num * 8));
}
void func_020c1898(UnkStruct_020c1898 *p) {
    CopyFunc fn;
    u16 j;
    u16 count2;
    u16 offs;
    u8 *base;
    u16 i;
    u16 count;
    if (p->flush != 0) {
        LoadOam(p->type, (u16)(p->first * 8), &data_0212417c[p->type].oam[p->first], (u16)((p->last - p->first + 1) * 8));
    } else {
        base = (u8 *)&data_0212417c[p->type].oam[p->first];
        count = p->last - p->first + 1;
        offs = p->first * 8;
        fn = data_02113a24[p->type];
        for (i = 0; i < count; i++) {
            fn(base, offs, 6);
            offs += 8;
            base += 8;
        }
        if (IsAffineValid(p)) {
            u16 offs2;
            u8 *base2;
            base2 = (u8 *)&((Aff_020c1898 *)data_0212417c[p->type].oam)[p->affFirst];
            count2 = ((u16 *)p)[6] - p->affFirst + 1;
            offs2 = p->affFirst * 32;
            fn = data_02113a24[p->type];
            for (j = 0; j < count2; j++) {
                fn(base2 + 6, offs2 + 6, 2);
                fn(base2 + 14, offs2 + 14, 2);
                fn(base2 + 22, offs2 + 22, 2);
                fn(base2 + 30, offs2 + 30, 2);
                offs2 += 32;
                base2 += 32;
            }
        }
    }
}

#pragma thumb reset
