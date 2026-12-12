#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 month;
    u8 day;
    u16 nickName[11];
    u16 nickNameLength;
    u16 comment[27];
    u16 commentLength;
} UnkOwnerInfo_02052be4;

typedef struct {
    u32 f0;
} UnkPkt_02052be4;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_02052be4 *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_02052be4;

extern char data_02108850[];
void func_020d8578(UnkOwnerInfo_02052be4 *);
s32 func_0206c9c0(const char *);
s32 func_0206c9d4(const char *);
typedef struct { s32 p; } UnkVal_02052be4;
void func_0206c1e8(UnkVal_02052be4, u8);

#pragma thumb on
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    v->a = a;
    v->b = b;
    func_0206c1e8(*(UnkVal_02052be4 *)&v->a, b);
}

void func_02052be4(void *unused, UnkArg_02052be4 *arg)
{
    UnkOwnerInfo_02052be4 info;
    u32 key = arg->pkt->f0;
    func_020d8578(&info);
    switch (key) {
    case 0x003f4d34: {
        UnkVar_w15 v;
        VarInit(&v, func_0206c9c0(data_02108850) + 2, 5);
        func_0206c61c(arg->f14, &v);
        func_0206c784(&v);
        break;
    }
    case 0xe77a2233: {
        char buf[27] = {0};
        UnkVar_w15 v;
        s32 len = info.commentLength;
        u8 i;
        for (i = 0; i < len; i++) {
            buf[i] = info.comment[i];
        }
        buf[len] = 0;
        VarInit(&v, func_0206c9d4(buf) + 2, 5);
        func_0206c61c(arg->f14, &v);
        func_0206c784(&v);
        break;
    }
    case 0x19632475: {
        UnkVar_w15 v;
        v.a = info.favoriteColor;
        v.b = 2;
        func_0206c61c(arg->f14, &v);
        func_0206c784(&v);
        break;
    }
    case 0xd0d1dd8f: {
        UnkVar_w15 v;
        v.a = info.language;
        v.b = 2;
        func_0206c61c(arg->f14, &v);
        func_0206c784(&v);
        break;
    }
    }
}
#pragma thumb reset
