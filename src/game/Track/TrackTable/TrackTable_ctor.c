// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#pragma thumb on
struct Rec_02033e9c;
typedef struct { s32 f0; u8 f4[0xc]; u8 f10[0xc]; } UnkObj_02033e9c;
#ifdef __cplusplus
extern "C" {
#endif
extern char data_02107050[];
extern char data_0210705c[];
extern char data_02107068[];
extern char data_02107074[];
extern char data_02107080[];
extern char data_02107088[];
extern char data_02107090[];
extern char data_02107098[];
extern char data_021070a4[];
extern char data_021070ac[];
extern char data_021070b8[];
extern char data_021070c4[];
extern char data_021070d0[];
extern char data_021070d8[];
extern char data_021070e4[];
extern char data_021070ec[];
extern char data_021070f8[];
extern char data_02107104[];
extern char data_02107110[];
extern char data_0210711c[];
extern char data_02107128[];
extern char data_02107134[];
extern char data_02107140[];
extern char data_0210714c[];
extern char data_02107158[];
extern char data_02107168[];
extern char data_02107174[];
void TrackInfoMap_ctor(void *, s32);
void TrackNameMap_ctor(void *, s32);
void TrackTable_ScanTrackFolders(UnkObj_02033e9c *);
Rec_02033e9c *TrackInfo_ctor(Rec_02033e9c *, const char *, s32, s32, s32, s32);
void TrackTable_AddTrack(UnkObj_02033e9c *, const Rec_02033e9c &);
UnkObj_02033e9c *TrackTable_ctor(UnkObj_02033e9c *o);
#ifdef __cplusplus
}
#endif
struct Rec_02033e9c { u8 data[0x24]; Rec_02033e9c(const char *n, s32 a, s32 b, s32 c, s32 d) { TrackInfo_ctor(this, n, a, b, c, d); } };
UnkObj_02033e9c *TrackTable_ctor(UnkObj_02033e9c *o) {
    o->f0 = -1;
    TrackInfoMap_ctor(o->f4, 0x20);
    TrackNameMap_ctor(o->f10, 0x20);
    TrackTable_ScanTrackFolders(o);
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107050, 0, 1, 0, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_0210705c, 0, 2, 1, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107068, 0, 0, 2, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107074, 4, 1, 3, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107080, 4, 0, 4, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107088, 4, 2, 5, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107090, 5, 0, 6, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107098, 5, 1, 7, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070a4, 5, 2, 8, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070ac, 2, 0, 9, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070b8, 2, 1, 10, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070c4, 2, 2, 11, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070d0, 1, 0, 12, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070d8, 1, 1, 13, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070e4, 1, 2, 14, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070ec, 7, 0, 15, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_021070f8, 7, 1, 16, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107104, 7, 2, 17, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107110, 6, 0, 18, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_0210711c, 6, 1, 19, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107128, 6, 2, 20, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107134, 3, 0, 21, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107140, 3, 1, 22, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_0210714c, 3, 2, 23, 0));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107158, 8, 0, -1, 1));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107168, 10, 0, -1, 1));
    TrackTable_AddTrack(o, Rec_02033e9c(data_02107174, 9, 0, -1, 1));
    return o;
}
#pragma thumb reset
