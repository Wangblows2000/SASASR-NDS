#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x3c];
    void *f3c;
} UnkMgr_0204ea74;

typedef struct {
    u8 name[0x18];
} UnkEnt_0204ea74;

typedef struct {
    u32 crc;
    u16 name[12];
    u32 f1c;
} UnkMsg_0204ea74;

typedef struct {
    u8 pad[0x1324];
    u8 f1324;
    u8 pad1325[0x23];
    u32 f1348;
} UnkStruct_0204ea74;

extern char data_0210849c[];
extern char data_021084e4[];
extern char data_021085ac[];
extern char data_0210852c[];
extern char data_021085d4[];
extern char data_02108600[];
extern void *gLeaderboardTimes;
extern u8 *gGameData;
extern UnkMgr_0204ea74 *data_027e018c;
u32 strlen(const char *s);
u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
void RequestLimiter_RemoveExpired(void *);
BOOL RequestLimiter_TryAdd(void *);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
u32 MATH_CalcChecksum8(void *p, u32 n);
s32 DWC_RnkPutScoreAsync(u32 idx, u32 b, u16 id, UnkMsg_0204ea74 *m, u32 size);

static inline u16 GetId_0204ea74(u32 idx) {
    u16 id = 0;
    u8 *q;
    if (gLeaderboardTimes != 0 && idx < 0x18) {
        q = gGameData + 0x126;
        if (q != 0) {
            id = ((u16 *)q)[idx];
        }
    }
    return id;
}

static inline u32 Inner_0204ea74(u32 idx) {
    u8 *q;
    u8 v = 0;
    if (idx < 0x18) {
        q = gGameData + 0x126;
        if (q != 0) {
            v = q[idx + 0x30];
        }
    }
    return v;
}

void Leaderboards_PutScore(UnkStruct_0204ea74 *o, u32 idx, u32 b) {
    u16 id;
    u8 i;
    UnkEnt_0204ea74 *e;
    UnkMsg_0204ea74 m;

    RequestLimiter_RemoveExpired(data_027e018c->f3c);
    if (!RequestLimiter_TryAdd(data_027e018c->f3c)) {
        o->f1348 = Hash_Lookup2(data_0210849c, strlen(data_0210849c), 0x04c11db7);
        return;
    }
    o->f1324 = 0;
    id = GetId_0204ea74(idx);
    if (id == 0) {
        return;
    }
    e = (UnkEnt_0204ea74 *)(gGameData + 0x10) + gGameData[0x1484];
    {
        u16 buf[11] = {0};
        if (e != 0) {
        for (i = 0; i < 10; i++) {
            buf[i] = e->name[i];
        }
        buf[10] = 0;
        if (gLeaderboardTimes != 0) {
            m.f1c = Inner_0204ea74(idx);
        } else {
            m.f1c = 0;
        }
        MIi_CpuCopy16(buf, m.name, 0x18);
        m.name[11] = 0;
        m.crc = MATH_CalcChecksum8(m.name, 0x1c);
        switch (DWC_RnkPutScoreAsync(idx, b, id, &m, 0x20)) {
        case 0:
            o->f1324 = 1;
            return;
        case 1:
            o->f1348 = Hash_Lookup2(data_021084e4, strlen(data_021084e4), 0x04c11db7);
            return;
        case 7:
            o->f1348 = Hash_Lookup2(data_021085ac, strlen(data_021085ac), 0x04c11db7);
            return;
        case 2:
            o->f1348 = Hash_Lookup2(data_0210852c, strlen(data_0210852c), 0x04c11db7);
            return;
        case 8:
            o->f1348 = Hash_Lookup2(data_021085d4, strlen(data_021085d4), 0x04c11db7);
            return;
        case 9:
            o->f1348 = Hash_Lookup2(data_02108600, strlen(data_02108600), 0x04c11db7);
            return;
        }
        }
    }
}

#pragma thumb reset
