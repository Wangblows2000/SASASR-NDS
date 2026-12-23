#include <nitro/types.h>

typedef struct {
    u8 pad0[0xb08];
    s32 mode;
    s32 count;
} Ctx_02018b74;

extern u8 sPickupFrequency[18][6];
extern void *gRaceParams;
extern Ctx_02018b74 *gGameData;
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

void Pickup_Place(void *o, void *p, s32 n);
void *RaceParams_GetPickupRoot(void *p);
void sprintf(char *buf, const char *fmt, ...);
void *ParamFile_FindTable(void *p, const char *name);
void *ParamTable_FindRow(void *p, const char *name);
u8 ParamRow_GetInt(void *p, const char *key, s32 def);

#pragma thumb on

BOOL Pickup_PostInit(u8 *obj) {
    char name[16];
    char row[8];
    void *res;
    s32 count;
    void *tbl;
    void *node;
    s32 i;
    s32 c;

    Pickup_Place(obj, obj + 4, 1);
    if (sPickupFrequency[0][0] != 0) {
        goto end;
    }
    res = RaceParams_GetPickupRoot(gRaceParams);
    count = gGameData->count;
    if (gGameData->mode == 14) {
        c = 'B';
    } else {
        c = (s8)(count + '0');
    }
    sprintf(name, data_02104834, c);
    tbl = ParamFile_FindTable(res, name);
    for (i = 0; i < count; i++) {
        sprintf(row, data_02104840, i + 1);
        node = ParamTable_FindRow(tbl, row);
        sPickupFrequency[1][i] = ParamRow_GetInt(node, data_02104844, 0);
        sPickupFrequency[2][i] = ParamRow_GetInt(node, data_0210484c, 0);
        sPickupFrequency[3][i] = ParamRow_GetInt(node, data_0210485c, 0);
        sPickupFrequency[4][i] = ParamRow_GetInt(node, data_02104864, 0);
        sPickupFrequency[5][i] = ParamRow_GetInt(node, data_02104870, 0);
        sPickupFrequency[6][i] = ParamRow_GetInt(node, data_02104878, 0);
        sPickupFrequency[7][i] = ParamRow_GetInt(node, data_02104888, 0);
        sPickupFrequency[8][i] = ParamRow_GetInt(node, data_02104890, 0);
        sPickupFrequency[9][i] = ParamRow_GetInt(node, data_021048a0, 0);
        sPickupFrequency[10][i] = ParamRow_GetInt(node, data_021048b0, 0);
        sPickupFrequency[11][i] = ParamRow_GetInt(node, data_021048bc, 0);
        sPickupFrequency[12][i] = ParamRow_GetInt(node, data_021048c4, 0);
        sPickupFrequency[13][i] = ParamRow_GetInt(node, data_021048d4, 0);
        sPickupFrequency[14][i] = ParamRow_GetInt(node, data_021048dc, 0);
        sPickupFrequency[15][i] = ParamRow_GetInt(node, data_021048e8, 0);
        sPickupFrequency[16][i] = 0;
        sPickupFrequency[17][i] = 0;
    }
    {
        s32 j;
        for (j = 0; j < count; j++) {
            s32 sum = 0;
            s32 k;
            for (k = 1; k <= 17; k++) {
                sum += sPickupFrequency[k][j];
            }
            sPickupFrequency[0][j] = sum;
        }
    }
end:
    return TRUE;
}

#pragma thumb reset
