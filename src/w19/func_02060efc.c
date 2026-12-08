// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/fs.h>

u32 func_02060f54(const char *path);
void *func_0203803c(s32 kind, u32 size);
void func_020d6280(void);

#pragma thumb on
u32 func_02060efc(const char *path, u8 **outBuf, u32 *outSize) {
    W19File f;
    u32 off = 0;
    *outBuf = NULL;
    if ((*outSize = func_02060f54(path)) != 0) {
        *outBuf = func_0203803c(2, *outSize);
        func_020cb280(&f);
        func_020cb61c(&f, path);
        while (off < *outSize) {
            func_020cb45c(&f, *outBuf + off, 0x4000);
            off += 0x4000;
            func_020d6280();
        }
        func_020cb3b8(&f);
    }
    return *outSize;
}
#pragma thumb reset
