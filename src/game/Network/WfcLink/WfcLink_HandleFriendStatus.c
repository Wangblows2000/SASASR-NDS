#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

typedef struct UnkStruct_02044bec_cb UnkStruct_02044bec_cb;
typedef struct {
    void *f0[7];
    void (*notify)(UnkStruct_02044bec_cb *self, u32 aid, void *info);
} UnkStruct_02044bec_vt;
struct UnkStruct_02044bec_cb {
    UnkStruct_02044bec_vt *vt;
};
typedef struct {
    u8 pad0[0x28];
    UnkStruct_02044bec_cb *cb;
} UnkStruct_02044bec_owner;

typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u8 pad1a[0x80 - 0x1a];
} UnkInfo_02044bec;

s32 NetLink_GetState(UnkStruct_wlobj *p);
u32 NetLink_NewMessage(UnkStruct_wlobj *p, s32 st);
void NetLink_PostMessage(UnkStruct_wlobj *p, u32 a, s32 b);
u32 STD_GetStringLength(const char *s);
s32 DWC_Base64Decode(const char *s, u32 n, void *out, u32 size);

static inline void Go(UnkStruct_wlobj *p, s32 *st) {
    u32 r = NetLink_NewMessage(p, *st);
    *st -= 12;
    NetLink_PostMessage(p, r, *st);
}

void WfcLink_HandleFriendStatus(UnkStruct_wlobj *p, u32 aid, u32 kind, const char *str) {
    UnkInfo_02044bec info;
    switch (kind) {
    case 0:
        if (p->f31a8 == 5 && (NetLink_GetState(p) == 7 || NetLink_GetState(p) == 4) && aid == p->f3344) {
            s32 st = 11;
            Go(p, &st);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    if (kind != 0 && str[0] != 0) {
        if (DWC_Base64Decode(str, STD_GetStringLength(str), &info, 0x80) > 0) {
            p->f329e[aid] = info.f18;
            if (p->f3370) {
                UnkStruct_02044bec_cb *cb = ((UnkStruct_02044bec_owner *)p->f3370)->cb;
                cb->vt->notify(cb, aid, &info);
            }
        }
    } else {
        if (p->f3370) {
            UnkStruct_02044bec_cb *cb = ((UnkStruct_02044bec_owner *)p->f3370)->cb;
            cb->vt->notify(cb, aid, 0);
            p->f329e[aid] = 0;
        }
    }
}

#pragma thumb reset
