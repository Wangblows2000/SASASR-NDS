#include <nitro/types.h>

#pragma thumb on

typedef struct UnkRom_0212947c {
    u32 dma;
    u32 lockId;
} UnkRom_0212947c;

typedef struct UnkArc_020cc528 {
    u8 pad0[0x14];
    u32 flags; /* 0x14 */
} UnkArc_020cc528;

typedef struct UnkRange_020cc528 {
    u32 ofs;
    u32 size;
} UnkRange_020cc528;

extern UnkRom_0212947c data_0212947c;
extern UnkArc_020cc528 data_02129484;
extern char data_02113a70[];
extern char data_02113a74[];

void func_020c9494(void);
u32 func_020d6784(void);
void func_020cae9c(UnkArc_020cc528 *arc);
void func_020caeb0(UnkArc_020cc528 *arc, const char *name, u32 len);
s32 func_020d849c(void);
u8 *func_020c9594(void);
void func_020cc334(UnkArc_020cc528 *arc, void *proc, u32 flags);
void func_020cc294(UnkArc_020cc528 *arc, u32 base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, void *read, void *write);
void func_020cc524(UnkArc_020cc528 *arc);
void func_020cac10(const char *name);
void func_020cc4cc(void);
void func_020cc4a0(void);
void func_020cc50c(void);
void func_020cc51c(void);
void func_020cc520(void);

static inline BOOL IsLoaded(volatile UnkArc_020cc528 *arc) {
    return (arc->flags & 2) ? TRUE : FALSE;
}

void func_020cc528(u32 dma) {
    func_020c9494();
    data_0212947c.dma = dma;
    data_0212947c.lockId = func_020d6784();
    func_020cae9c(&data_02129484);
    func_020caeb0(&data_02129484, data_02113a70, 3);
    if (func_020d849c() == 1) {
        u8 *hdr = func_020c9594();
        UnkRange_020cc528 *fnt = (UnkRange_020cc528 *)(hdr + 0x40);
        UnkRange_020cc528 *fat = (UnkRange_020cc528 *)(func_020c9594() + 0x48);
        func_020cc334(&data_02129484, func_020cc4cc, 0x682);
        if (fnt->ofs != (u32)-1 && fnt->ofs != 0 && fat->ofs != (u32)-1 && fat->ofs != 0) {
            func_020cc294(&data_02129484, 0, fat->ofs, fat->size, fnt->ofs, fnt->size, func_020cc4a0, 0);
        }
    } else {
        func_020cc524(&data_02129484);
    }
    if (!IsLoaded(&data_02129484)) {
        func_020cc334(&data_02129484, func_020cc50c, (u32)-1);
        func_020cc294(&data_02129484, 0, 0, 0, 0, 0, func_020cc51c, func_020cc520);
    }
    func_020cac10(data_02113a74);
}

#pragma thumb reset
