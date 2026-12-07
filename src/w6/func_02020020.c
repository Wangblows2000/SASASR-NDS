// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern "C" {
extern char data_02104fa4[];
s32 func_020e378c(const char *);
void func_020e1294(void *, const void *, s32);
}

struct UnkEntry_02020020 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 f10;
    char name[11];
    s32 f1c;

    void SetName(const char *s) {
        s32 n = func_020e378c(s);
        if (n > 10) {
            n = 10;
        } else if (n == 0) {
            name[0] = 0;
            return;
        }
        func_020e1294(name, s, n);
        name[n] = 0;
    }
    void Reset() {
        f10 = 0;
        f8 = 0;
        f4 = 0;
        fc = 0;
        f0 = 0;
        SetName(data_02104fa4);
        f1c = 0;
    }
};

struct UnkGroup_02020020 {
    u32 f0;
    UnkEntry_02020020 e[6];

    void Reset() {
        u32 i;
        for (i = 0; i < 6; i++) {
            e[i].Reset();
        }
        f0 = 0;
    }
};

struct UnkStruct_02020020 {
    u8 pad0[0x24];
    UnkGroup_02020020 g[4];
    u32 f334;
    u32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
    u32 f348;
    u8 f34c;
    u8 f34d;
    u8 f34e;

    void ResetFirst() {
        g[0].Reset();
        f33c++;
    }
};

extern "C" void func_02020020(UnkStruct_02020020 *p) {
    u32 i;
    p->f33c = 0;
    p->f344 = 0;
    p->f348 = 0;
    p->f338 = 0;
    p->f334 = 0;
    p->f34e = 0;
    for (i = 0; i < 4; i++) {
        p->g[i].Reset();
    }
}

#pragma thumb reset
