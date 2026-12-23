// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern "C" {
extern char data_02104fa4[];
s32 func_020e378c(const char *);
void func_020e1294(void *, const void *, s32);
}

struct UnkEntry_0202069c {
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

struct UnkGroup_0202069c {
    u32 f0;
    UnkEntry_0202069c e[6];

    void Reset() {
        u32 i;
        for (i = 0; i < 6; i++) {
            e[i].Reset();
        }
        f0 = 0;
    }
};

struct UnkStruct_0202069c {
    u8 pad0[0x24];
    UnkGroup_0202069c g[4];
    u32 f334;
    u32 f338;
    u32 f33c;
};

extern "C" u32 func_0202069c(UnkStruct_0202069c *p) {
    p->g[0].Reset();
    return ++p->f33c;
}

#pragma thumb reset
