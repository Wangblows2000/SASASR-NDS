#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020b3944 UnkStruct_020b3944;
typedef void (*Cb_020b3944)(UnkStruct_020b3944 *o, int ev, void *a, void *ud);
struct UnkStruct_020b3944 {
    u8 pad0[0x7c];
    char *buf;
    s32 len;
    u8 pad84[0x488 - 0x84];
    Cb_020b3944 cb;
    u8 pad48c[0x494 - 0x48c];
    void *ud;
};

extern const char *sQueryErrorPrefix_sb_serverlist;
extern void *SBNullServer;

u32 strlen(const char *s);
int strncmp(const char *a, const char *b, u32 n);
void SBSetLastListErrorPtr(UnkStruct_020b3944 *o, char *s);
void SBServerListDisconnect(UnkStruct_020b3944 *o);

void ErrorDisconnect(UnkStruct_020b3944 *o) {
    s32 len = o->len;
    if (len > 0) {
        const char *s = sQueryErrorPrefix_sb_serverlist;
        if (len > strlen(s)) {
            const char *s2 = sQueryErrorPrefix_sb_serverlist;
            char *buf = o->buf;
            if (strncmp(buf, s2, strlen(s2)) == 0) {
                SBSetLastListErrorPtr(o, buf + strlen(s));
                o->cb(o, 5, SBNullServer, o->ud);
            }
        }
    }
    o->cb(o, 4, SBNullServer, o->ud);
    SBServerListDisconnect(o);
}

#pragma thumb reset
