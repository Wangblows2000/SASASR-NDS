// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/fs.h>

u32 UiFile_GetSize(const char *path);
void *Heap_Alloc(s32 kind, u32 size);
void OS_WaitAnyIrq(void);

#pragma thumb on
u32 UiFile_Load(const char *path, u8 **outBuf, u32 *outSize) {
    W19File f;
    u32 off = 0;
    *outBuf = NULL;
    if ((*outSize = UiFile_GetSize(path)) != 0) {
        *outBuf = Heap_Alloc(2, *outSize);
        FS_InitFile(&f);
        FS_OpenFile(&f, path);
        while (off < *outSize) {
            FS_ReadFile(&f, *outBuf + off, 0x4000);
            off += 0x4000;
            OS_WaitAnyIrq();
        }
        FS_CloseFile(&f);
    }
    return *outSize;
}
#pragma thumb reset
