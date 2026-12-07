// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205ddf4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(void *a, u32 b, void *c, u32 d, s8 e);
    virtual void v8();
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    UnkObj_0205ddf4 *f4;
    void *f8;
    u32 fc;
    void *f10;
    u32 f14;
};

extern "C" {

extern UnkStruct_02118b74 data_02118b74;
extern char data_0210a3cc[];
extern char data_0210a3d8[];
extern u8 data_02118aec[];

void func_02056ff4(char *buf, u32 size, const char *fmt, ...);
void *func_0205e538(u8 i, char *name, UnkObj_0205ddf4 *o);
void *func_0205e560(u8 i, char *name, UnkObj_0205ddf4 *o);
void func_02057c34(UnkObj_0205ddf4 *o, void *r);
void func_020583d0(UnkObj_0205ddf4 *o, void *r);
void func_0205708c(void *dst, const char *src, u32 size);

s32 func_0205ddf4(UnkObj_0205ddf4 *obj, const char *name, s32 n1, s32 n2) {
    char buf[0x80];
    s32 i;
    void *r;
    if (obj == NULL) {
        return 1;
    }
    data_02118b74.f4 = obj;
    data_02118b74.f4->v7(data_02118b74.f10, data_02118b74.fc, data_02118b74.f8, data_02118b74.f14, data_02118b74.f1);
    data_02118b74.f4->v8();
    for (i = 0; i < n1; i++) {
        func_02056ff4(buf, 0x80, data_0210a3cc, i);
        r = func_0205e538(i, buf, data_02118b74.f4);
        if (r != NULL) {
            func_02057c34(data_02118b74.f4, r);
        }
    }
    for (i = 0; i < n2; i++) {
        func_02056ff4(buf, 0x80, data_0210a3d8, i);
        r = func_0205e560(i, buf, data_02118b74.f4);
        if (r != NULL) {
            func_020583d0(data_02118b74.f4, r);
        }
    }
    if (data_02118b74.f4 != NULL) {
        func_0205708c(data_02118aec, name, 0x40);
    }
    return 0;
}

}

#pragma thumb reset
