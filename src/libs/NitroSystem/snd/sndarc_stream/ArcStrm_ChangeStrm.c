#include <nitro/types.h>

typedef struct {
    u32 data;
    u32 len;
} UnkInfo_020c8b5c;

typedef struct {
    u32 id;
    u32 pos;
} UnkKey_020c8b5c;

typedef struct UnkStrm_020c8b5c UnkStrm_020c8b5c;

typedef BOOL (*UnkReqFunc_020c8b5c)(u32 mode, UnkKey_020c8b5c *key, UnkInfo_020c8b5c *info, u32 arg);
typedef void (*UnkStopFunc_020c8b5c)(UnkStrm_020c8b5c *s);
typedef BOOL (*UnkSetupFunc_020c8b5c)(UnkStrm_020c8b5c *s, u32 hdr);

struct UnkStrm_020c8b5c {
    u8 pad0[0xc8];
    u8 format;
    u8 padc9[3];
    u16 rate;
    u8 padce[0x4a];
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 loop : 1;
    u32 pending : 1;
    u8 pad11c[0x28];
    UnkReqFunc_020c8b5c reqFunc;
    u32 reqArg;
    u32 cur;
    u32 id;
    u8 pad154[0x14];
    u32 loopLen;
    UnkSetupFunc_020c8b5c setup;
    UnkStopFunc_020c8b5c stop;
};

void *NNS_SndArcGetStrmInfo(u32 data);
void ArcStrm_SetSourceFuncs(UnkStrm_020c8b5c *s, u32 hdr);

#pragma thumb on
void ArcStrm_ChangeStrm(UnkStrm_020c8b5c *s)
{
    UnkKey_020c8b5c key;
    UnkInfo_020c8b5c info;
    u32 *hdr;
    u8 format;
    u16 rate;

    key.id = s->id;
    key.pos = s->cur;
    info.data = key.pos;
    info.len = 0;
    if (!s->reqFunc(0, &key, &info, s->reqArg)) {
        return;
    }
    hdr = NNS_SndArcGetStrmInfo(info.data);
    if (hdr == NULL) {
        return;
    }
    format = s->format;
    rate = s->rate;
    s->stop(s);
    ArcStrm_SetSourceFuncs(s, *hdr);
    if (!s->setup(s, *hdr)) {
        return;
    }
    if (rate != s->rate) {
        return;
    }
    if (format == 0 && s->format != 0) {
        return;
    }
    if (format != 0 && s->format == 0) {
        return;
    }
    s->cur = info.data;
    s->loopLen = (u32)(((u64)s->rate * info.len) / 1000);
    if (s->loopLen != 0 && s->format == 2) {
        s->loop = 1;
    } else {
        s->loop = 0;
    }
    s->pending = 0;
}
#pragma thumb reset
