#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    u8 b[0x14];
} UnkName_020516d0;

typedef struct {
    UnkName_020516d0 n;
    u16 term;
} UnkBuf_020516d0;

typedef struct {
    u8 pad0[8];
    char *f8;
} UnkDst_020516d0;

typedef struct {
    s32 f0;
    s32 f4;
} UnkPkt_020516d0;

typedef struct {
    u8 pad0[8];
    u8 *type;
    UnkPkt_020516d0 *pkt;
} UnkArg_020516d0;

extern u8 *gGameData;
extern void *data_027e018c;
extern void *gRaceResults;
extern char data_0210883c[];
extern char data_021086a8[];
void ScriptValue_AddRef(s32, u8);
void *NetManager_GetMultibootParent(void *);
typedef struct {
    u16 id;
    UnkName_020516d0 n;
} UnkEnt_020516d0;
UnkEnt_020516d0 *MultibootParent_GetChildInfo(void *, u16);
u16 *RaceResults_GetOpponentName(void *);
u32 strlen(const char *);
u32 Hash_Lookup2(const char *, u32, u32);
const char *Text_ToPrintableAscii(u16 *, u32);
s32 OS_SPrintf(char *dst, const char *fmt, ...);

#pragma thumb on
static inline void CopyName(UnkBuf_020516d0 *d, UnkEnt_020516d0 *e) {
    u8 *dd = (u8 *)d;
    u8 *ss = (u8 *)&e->n;
    u32 k = 0x14;
    do {
        *dd++ = *ss++;
    } while (--k);
    d->term = 0;
}

static inline void Get(u32 *d, u32 x) { *d = x; }
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    v->a = a;
    v->b = b;
    ScriptValue_AddRef(a, b);
}

void ScriptNet_GetSingleCardPlayerName(void *unused, UnkArg_020516d0 *arg) {
    UnkBuf_020516d0 name;
    UnkVar_w15 v;
    UnkDst_020516d0 *dst;
    const char *s;

    VarInit(&v, arg->pkt->f0, *arg->type);
    Get((u32 *)&dst, v.a);
    if (arg->pkt->f4 == 0) {
        s = (const char *)(gGameData + 0x10 + gGameData[0x1484] * 0x18);
    } else {
        u16 *n = NULL;
        if (NetManager_GetMultibootParent(data_027e018c) != 0) {
            UnkEnt_020516d0 *p = MultibootParent_GetChildInfo(NetManager_GetMultibootParent(data_027e018c), (u16)arg->pkt->f4);
            if (p != NULL) {
                CopyName(&name, p);
                n = (u16 *)&name;
            }
        } else {
            n = RaceResults_GetOpponentName(gRaceResults);
        }
        s = Text_ToPrintableAscii(n, Hash_Lookup2(data_0210883c, strlen(data_0210883c), 0x04c11db7));
    }
    if (s != NULL) {
        OS_SPrintf(dst->f8, data_021086a8, s);
    } else {
        dst->f8[0] = 0;
    }
    ScriptVariant_dtor(&v);
}
#pragma thumb reset
