// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02065490 {
    u8 pad0[4];
    void *f4;
    u32 f8;
    u8 padc[4];
    void *f10;
    u32 f14;
    u8 pad18[0x28 - 0x18];
    void *f28;
    u32 f2c;
    u8 pad30[4];
    void *f34;
    u32 f38;
    u8 pad3c[0x4c - 0x3c];
    char f4c[0x178 - 0x4c];
    char f178[0x2bc - 0x178];
};

extern "C" {
extern UnkObj_02065490 *gUiCurrentPackage;
extern char data_0210accc[];
extern char data_0210acd4[];
extern char data_0210acdc[];
void UiPackageManager_RegisterHandlers(const char *a);
void *_Znwm(u32 size);
UnkObj_02065490 *UiPackage_ctor(void *p);
void String_Concat(char *dst, const char *a, const char *b);
u32 UiFile_LoadCompressed(const char *path, void **outBuf, u32 *outSize, s32 n);
u32 UiFile_Load(const char *path, void **outBuf, u32 *outSize, s32 n);
}

extern "C" UnkObj_02065490 *UiPackageManager_Load(const char *a, const char *dir, const char *sub) {
    char p1[0x12c];
    char p2[0x12c];
    char p3[0x12c];
    char p4[0x12c];
    char p5[0x12c];
    UnkObj_02065490 *o;
    if (*(const u8 *)a == 0) {
        UiPackageManager_RegisterHandlers(a);
    }
    o = (UnkObj_02065490 *)_Znwm(0x2bc);
    if (o != NULL) {
        o = UiPackage_ctor(o);
    }
    gUiCurrentPackage = o;
    String_Concat(p1, dir, data_0210accc);
    String_Concat(p2, dir, data_0210acd4);
    String_Concat(o->f4c, dir, data_0210acdc);
    UiFile_LoadCompressed(p1, &o->f4, &o->f8, 0x40);
    UiFile_Load(p2, &o->f10, &o->f14, 0x40);
    if (sub != NULL) {
        String_Concat(p3, dir, sub);
        String_Concat(p4, p3, data_0210accc);
        String_Concat(p5, p3, data_0210acd4);
        String_Concat(o->f178, p3, data_0210acdc);
        UiFile_LoadCompressed(p4, &o->f28, &o->f2c, 0x40);
        UiFile_Load(p5, &o->f34, &o->f38, 0x40);
    }
    gUiCurrentPackage = 0;
    return o;
}

#pragma thumb reset
