#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    u8 f4;
} Sub_02033168;

typedef struct {
    u8 pad0[0x2018];
    u8 f2018[1];
} Mgr_02033168;

typedef struct {
    u8 pad0[0x54];
    void *f54[0x20];
    Sub_02033168 *fd4[0x20];
    s32 f154;
    s32 f158;
    u32 *f15c;
} UnkStruct_02033168;

extern Mgr_02033168 *data_027e0188;
void func_02039c14(Mgr_02033168 *m, void *o, s32 mode);

#pragma thumb on

void func_02033168(UnkStruct_02033168 *p, s32 sel)
{
    s32 i;
    if (p->f158 == sel)
        return;
    p->f158 = sel;
    for (i = 0; i < p->f154; i++) {
        if (i == sel) {
            func_02039c14(data_027e0188, p->f54[i], 0);
            if (p->fd4[i] != NULL)
                func_02039c14(data_027e0188, p->fd4[i], 0);
            data_027e0188->f2018[i] = 1;
            if (p->fd4[i] != NULL)
                p->fd4[i]->f4 = 0;
        } else if ((p->f15c[sel] >> i) & 1) {
            func_02039c14(data_027e0188, p->f54[i], 2);
            if (p->fd4[i] != NULL)
                func_02039c14(data_027e0188, p->fd4[i], 2);
            data_027e0188->f2018[i] = 1;
            if (p->fd4[i] != NULL)
                p->fd4[i]->f4 = 0;
        } else {
            func_02039c14(data_027e0188, p->f54[i], 2);
            if (p->fd4[i] != NULL)
                func_02039c14(data_027e0188, p->fd4[i], 2);
            data_027e0188->f2018[i] = 0;
            if (p->fd4[i] != NULL)
                p->fd4[i]->f4 = 1;
        }
    }
}

#pragma thumb reset
