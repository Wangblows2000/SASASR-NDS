// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x60 - 0x54];
    s32 f60;
} Player_02021eec;

typedef struct {
    s32 n;
    u8 pad4[4];
    Player_02021eec *tab[1];
} List_02021eec;

static inline s32 Count_02021eec(const List_02021eec *l)
{
    return l->n;
}

struct Game_02021eec {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void Draw();
    virtual void v1c();
    virtual void v1d();
    virtual void Update();
    virtual void Finish();
    u32 f4;
    u8 *f8;
    List_02021eec fc;
    u8 pad18[0x1a4 - 0x18];
    u8 f1a4[0x214 - 0x1a4];
    s32 f214;
    u8 pad218[0x21c - 0x218];
    s32 f21c;
    u8 pad220[0x22c - 0x220];
    s32 f22c;
};

extern "C" {
extern u8 *gRace;
extern void *gHudWinStars;
void MissionGatesMode_UpdateObjective(Game_02021eec *o, s32 v);
s32 GateList_FindTouched(List_02021eec *l, u8 *racer);
void STAudio_Play(u32 id, s32 a, s32 b);
void GateList_SetPassed(List_02021eec *l, s32 idx);
s32 MissionGatesMode_GetObjectiveForNode(Game_02021eec *o, s32 v);
void RacerCounters_Add(void *p, s32 a, s32 b);
void Hud_ShowGateScored(void *p);
void HudWinStars_StartStream(void *p, s32 a, s32 b);
void MissionMode_UpdateCrashPenalty(Game_02021eec *o);
void MissionMode_UpdateStars(Game_02021eec *o, s32 a);
void MissionMode_StoreResult(Game_02021eec *o);
void Race_SetState(void *p, s32 a);
void Hud_HideOverlays(void *p);
void Hud_HideGateInstruction(void *p);
BOOL Race_GetTimer(void *p);
void MissionEndMessages_PlayResult(void *p, u8 *q, s32 a);
void MissionEndMessages_ShowFinish(void *p);
void MissionMode_SetFailed(Game_02021eec *o);
void MissionMode_ShowTimeOutMessage(Game_02021eec *o);
void MissionGatesMode_Update(Game_02021eec *o);
}

#pragma thumb on

static inline void Skip_02021eec(Game_02021eec *o, const List_02021eec *l)
{
    while (++o->f214 < Count_02021eec(l)) {
        if (MissionGatesMode_GetObjectiveForNode(o, l->tab[o->f214]->f50) != 4) {
            break;
        }
        if (!o->f1a4[o->f214]) {
            break;
        }
    }
}

void MissionGatesMode_Update(Game_02021eec *o)
{
    BOOL ok;
    s32 idx;
    Player_02021eec *p;
    s32 m;
    s32 t;

    MissionGatesMode_UpdateObjective(o, *(s32 *)(o->f8 + 0xb50));
    if (!o->f8[0xacc]) {
        idx = GateList_FindTouched(&o->fc, o->f8);
        if (idx != -1) {
            p = o->fc.tab[idx];
            ok = TRUE;
            m = o->f22c;
            if (m != 0) {
                if (m == 4) {
                    if (idx != o->f214) {
                        ok = FALSE;
                    }
                } else {
                    t = p->f60;
                    if ((t == 2 && m != 1) || (t == 0 && m != 2) || (t == 1 && m != 3)) {
                        ok = FALSE;
                    }
                }
            }
            STAudio_Play(ok ? 0x9dcfa1d2 : 0x330c48b6, 0, 0);
            GateList_SetPassed(&o->fc, idx);
            if (ok) {
                o->f21c++;
                if (o->f22c == 4) {
                    Skip_02021eec(o, &o->fc);
                }
            }
            if (ok) {
                RacerCounters_Add(o->f8 + 0x7b4, 6, 10);
                Hud_ShowGateScored(*(void **)(gRace + 0x4c));
                HudWinStars_StartStream(gHudWinStars, 10, 2);
            } else {
                RacerCounters_Add(o->f8 + 0x7b4, 6, -5);
            }
        }
    }
    MissionMode_UpdateCrashPenalty(o);
    MissionMode_UpdateStars(o, 1);
    if (o->f8[0xacc]) {
        o->Finish();
        MissionMode_StoreResult(o);
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
    }
    o->Update();
    if (o->f8[0xacc]) {
        Hud_HideGateInstruction(*(void **)(gRace + 0x4c));
        if (Race_GetTimer(gRace)) {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 1);
            MissionEndMessages_ShowFinish(*(void **)(gRace + 0x5c));
        } else {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), o->f8, 0);
            MissionMode_SetFailed(o);
            MissionMode_ShowTimeOutMessage(o);
        }
    }
    o->Draw();
}
#pragma thumb reset
