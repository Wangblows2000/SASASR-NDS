#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x6a0];
    s32 f6a0;
    s32 f6a4;
    s32 f6a8;
    s32 f6ac;
    s32 f6b0;
    s32 f6b4;
    s32 f6b8;
    s32 f6bc;
    s32 f6c0;
    s32 f6c4;
    s32 f6c8;
    s32 f6cc;
    s32 f6d0;
    s32 f6d4;
    s32 f6d8;
    s32 f6dc;
    s32 f6e0;
    s32 f6e4;
    s32 f6e8;
    s32 f6ec;
    s32 f6f0;
    s32 f6f4;
    s32 f6f8;
    s32 f6fc;
    s32 f700;
    s32 f704;
    s32 f708;
    s32 f70c;
    s32 f710;
    s32 f714;
    s32 f718;
    s32 f71c;
    s32 f720;
    s32 f724;
    s32 f728;
    s32 f72c;
    s32 f730;
    s32 f734;
    s32 f738;
    s32 f73c;
    s32 f740;
    s32 f744;
    s32 f748;
    u8 pad74c[0x834 - 0x74c];
    s32 f834;
    s32 f838;
    s32 f83c;
} UnkStruct_02027664;

typedef struct {
    const char *name;
    u8 pad4[0x14];
} UnkEnt_02106130;

extern void *data_02114ed0;
extern void *data_021151ec;
extern UnkEnt_02106130 data_02106130[];
extern fx32 data_02105d50[];
extern fx32 data_02105ed0[];
extern char data_021064c0[];
extern char data_021064c4[];
extern char data_021064cc[];
extern char data_021064d8[];
extern char data_021064e0[];
extern char data_021064ec[];
extern char data_02106500[];
extern char data_02106518[];
extern char data_02106528[];
extern char data_02106538[];
extern char data_02106550[];
extern char data_02106558[];
extern char data_02106564[];
extern char data_02106578[];
extern char data_0210658c[];
extern char data_021065a8[];
extern char data_021065b8[];
extern char data_021065c8[];
extern char data_021065d8[];
extern char data_021065e4[];
extern char data_021065ec[];
extern char data_021065f4[];
extern char data_02106604[];
extern char data_02106614[];
extern char data_0210662c[];
extern char data_02106638[];
extern char data_02106644[];
extern char data_02106650[];
extern char data_02106660[];
extern char data_02106674[];
extern char data_02106684[];
extern char data_02106698[];
extern char data_021066a8[];
extern char data_021066b8[];
extern char data_021066c8[];
extern char data_021066d8[];
extern char data_021066f8[];
extern char data_02106704[];
extern char data_02106714[];
extern char data_02106720[];

void *func_02032378(void *);
void *func_0203afc4(void *, const char *);
void *func_0203ae58(void *, const char *);
const char *func_0203ad98(void *, const char *, const char *);
s32 func_0203ade4(void *, const char *, s32);
void func_0203c914(void *, void *, const char *, const char *, s32, s32);
void func_0203c910(void *, void *, const char *, const char *, s32, s32);
s32 func_020d680c(char *, const char *, ...);
fx32 func_020ce1a4(fx32, fx32);

/* The section and key names are locals (section first): CW then allocates callee-saved registers as the ROM does. */
#define GETI(fld, key, sec) { \
    const char *sn = sec; \
    const char *kn = key; \
    p->fld = func_0203ade4(s, kn, 0); \
    if (p->f834 == 0) func_0203c914(data_021151ec, &p->fld, kn, sn, 1, 0); \
}
#define GETS(fld, key, sec) { \
    const char *sn = sec; \
    const char *kn = key; \
    p->fld = (s32)func_0203ad98(s, kn, 0); \
    if (p->f834 == 0) func_0203c910(data_021151ec, &p->fld, kn, sn, 1, 0); \
}

void func_02027664(UnkStruct_02027664 *p) {
    char bufA[16];
    char bufB[16];
    char bufC[16];
    char bufD[16];
    char bufE[16];
    void *root;
    void *sec0;
    void *sec1;
    void *s;

    root = func_02032378(data_02114ed0);
    sec0 = func_0203afc4(root, data_021064c4);
    sec1 = func_0203afc4(root, data_021064cc);

    func_020d680c(bufA, data_021064c0, func_0203ad98(func_0203ae58(sec1, data_021064d8), data_02106130[p->f83c].name, 0));
    s = func_0203ae58(sec0, bufA);
    GETI(f6a8, data_021064e0, data_021064d8)
    GETI(f6c0, data_021064ec, data_021064d8)
    GETI(f70c, data_02106500, data_021064d8)
    p->f70c = 0x2000;

    func_020d680c(bufB, data_021064c0, func_0203ad98(func_0203ae58(sec1, data_02106518), data_02106130[p->f83c].name, 0));
    s = func_0203ae58(sec0, bufB);
    GETI(f6ac, data_02106528, data_02106518)
    GETI(f6c4, data_02106538, data_02106518)
    p->f6ac *= 14;

    func_020d680c(bufC, data_021064c0, func_0203ad98(func_0203ae58(sec1, data_02106550), data_02106130[p->f83c].name, 0));
    s = func_0203ae58(sec0, bufC);
    GETI(f6b8, data_02106558, data_02106550)
    GETI(f6bc, data_02106564, data_02106550)
    GETI(f6b0, data_02106578, data_02106550)
    GETI(f6b4, data_0210658c, data_02106550)
    GETS(f720, data_021065a8, data_02106550)
    GETS(f724, data_021065b8, data_02106550)
    GETS(f728, data_021065c8, data_02106550)
    GETS(f72c, data_021065d8, data_02106550)
    p->f6bc *= 5;
    p->f6b4 *= 5;

    func_020d680c(bufD, data_021064c0, func_0203ad98(func_0203ae58(sec1, data_021065e4), data_02106130[p->f83c].name, 0));
    s = func_0203ae58(sec0, bufD);
    GETI(f718, data_021065ec, data_021065e4)
    GETI(f6c8, data_021065f4, data_021065e4)
    GETI(f6cc, data_02106604, data_021065e4)
    GETI(f71c, data_02106614, data_021065e4)

    func_020d680c(bufE, data_021064c0, func_0203ad98(func_0203ae58(sec1, data_0210662c), data_02106130[p->f83c].name, 0));
    s = func_0203ae58(sec0, bufE);
    GETI(f6d0, data_02106638, data_0210662c)
    GETI(f6d4, data_02106644, data_0210662c)
    p->f6d8 = func_020ce1a4(p->f6d0, data_02105d50[13]);
    p->f6dc = func_020ce1a4(p->f6d4, data_02105ed0[10]);
    GETI(f6e0, data_02106650, data_0210662c)
    GETI(f6e4, data_02106660, data_0210662c)
    GETI(f6ec, data_02106674, data_0210662c)
    GETI(f6e8, data_02106684, data_0210662c)
    GETI(f6f0, data_02106698, data_0210662c)
    GETI(f6f4, data_021066a8, data_0210662c)
    GETI(f6f8, data_021066b8, data_0210662c)
    GETI(f6fc, data_021066c8, data_0210662c)
    GETI(f700, data_021066d8, data_0210662c)
    GETI(f704, data_021066f8, data_0210662c)
    GETI(f708, data_02106704, data_0210662c)
    GETI(f710, data_02106714, data_0210662c)
    GETI(f714, data_02106720, data_0210662c)

    p->f6f4 = 0x733;
    p->f708 = 2;
    if (p->f834 == 1) {
        switch (*(s32 *)(p->f6a0 + 0x88)) {
        case 0:
            p->f6f0 = 0xc00;
            break;
        case 1:
            p->f6f0 = 0x8cd;
            break;
        case 2:
        default:
            p->f6f0 = 0x733;
            break;
        }
    } else {
        p->f6f0 = 0xe66;
    }
    if (p->f838 != 1) {
        p->f748 = 3;
    } else {
        p->f748 = 1;
    }
}

#pragma thumb reset
