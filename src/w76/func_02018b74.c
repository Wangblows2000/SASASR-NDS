#include <nitro/types.h>

typedef struct {
    u8 pad0[0xb08];
    s32 mode;
    s32 count;
} Ctx_02018b74;

extern u8 data_02114cf8[18][6];
extern void *data_02114ed0;
extern Ctx_02018b74 *data_027e0064;
extern char data_02104834[];
extern char data_02104840[];
extern char data_02104844[];
extern char data_0210484c[];
extern char data_0210485c[];
extern char data_02104864[];
extern char data_02104870[];
extern char data_02104878[];
extern char data_02104888[];
extern char data_02104890[];
extern char data_021048a0[];
extern char data_021048b0[];
extern char data_021048bc[];
extern char data_021048c4[];
extern char data_021048d4[];
extern char data_021048dc[];
extern char data_021048e8[];

void func_02018e30(void *o, void *p, s32 n);
void *func_0203237c(void *p);
void func_020e2a38(char *buf, const char *fmt, ...);
void *func_0203afc4(void *p, const char *name);
void *func_0203ae58(void *p, const char *name);
u8 func_0203ad98(void *p, const char *key, s32 def);

#pragma thumb on

BOOL func_02018b74(u8 *obj) {
    char name[16];
    char row[8];
    void *res;
    s32 count;
    void *tbl;
    void *node;
    s32 i;
    s32 c;

    func_02018e30(obj, obj + 4, 1);
    if (data_02114cf8[0][0] != 0) {
        goto end;
    }
    res = func_0203237c(data_02114ed0);
    count = data_027e0064->count;
    if (data_027e0064->mode == 14) {
        c = 'B';
    } else {
        c = (s8)(count + '0');
    }
    func_020e2a38(name, data_02104834, c);
    tbl = func_0203afc4(res, name);
    for (i = 0; i < count; i++) {
        func_020e2a38(row, data_02104840, i + 1);
        node = func_0203ae58(tbl, row);
        data_02114cf8[1][i] = func_0203ad98(node, data_02104844, 0);
        data_02114cf8[2][i] = func_0203ad98(node, data_0210484c, 0);
        data_02114cf8[3][i] = func_0203ad98(node, data_0210485c, 0);
        data_02114cf8[4][i] = func_0203ad98(node, data_02104864, 0);
        data_02114cf8[5][i] = func_0203ad98(node, data_02104870, 0);
        data_02114cf8[6][i] = func_0203ad98(node, data_02104878, 0);
        data_02114cf8[7][i] = func_0203ad98(node, data_02104888, 0);
        data_02114cf8[8][i] = func_0203ad98(node, data_02104890, 0);
        data_02114cf8[9][i] = func_0203ad98(node, data_021048a0, 0);
        data_02114cf8[10][i] = func_0203ad98(node, data_021048b0, 0);
        data_02114cf8[11][i] = func_0203ad98(node, data_021048bc, 0);
        data_02114cf8[12][i] = func_0203ad98(node, data_021048c4, 0);
        data_02114cf8[13][i] = func_0203ad98(node, data_021048d4, 0);
        data_02114cf8[14][i] = func_0203ad98(node, data_021048dc, 0);
        data_02114cf8[15][i] = func_0203ad98(node, data_021048e8, 0);
        data_02114cf8[16][i] = 0;
        data_02114cf8[17][i] = 0;
    }
    {
        s32 j;
        for (j = 0; j < count; j++) {
            s32 sum = 0;
            s32 k;
            for (k = 1; k <= 17; k++) {
                sum += data_02114cf8[k][j];
            }
            data_02114cf8[0][j] = sum;
        }
    }
end:
    return TRUE;
}

#pragma thumb reset
