// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/fs.h>
#pragma always_inline on

static inline BOOL IsFile(W19File *f) {
    if (f->stat & 0x10) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static inline u32 LenClose(W19File *f) {
    u32 len = func_020cb628(f);
    func_020cb3b8(f);
    return len;
}

#pragma thumb on
extern "C" u32 func_02060f54(const char *path) {
    W19File f;
    func_020cb280(&f);
    func_020cb61c(&f, path);
    if (!IsFile(&f)) {
        return 0;
    }
    return LenClose(&f);
}
#pragma thumb reset
