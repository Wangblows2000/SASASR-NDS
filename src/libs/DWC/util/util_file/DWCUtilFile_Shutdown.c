// bss: 0x0212038c-0x02120390
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 pad4[0x84];
    u8 f88[0xe4 - 0x88];
    u16 fe4;
} UnkStruct_0212038c;

extern char data_0210e994[];
extern void FS_ChangeDir(const char *s);
extern void FS_UnloadArchiveTables(void *p);
extern void FS_UnloadArchive(void *p);
extern void FS_ReleaseArchiveName(void *p);
extern void OS_ReleaseLockID(u16 v);
extern void DWCUtilHeap_FreeAndClear(void *p);

UnkStruct_0212038c *sWork_util_file = 0;

void DWCUtilFile_Shutdown(void) {
    FS_ChangeDir(data_0210e994);
    FS_UnloadArchiveTables(sWork_util_file->f88);
    FS_UnloadArchive(sWork_util_file->f88);
    FS_ReleaseArchiveName(sWork_util_file->f88);
    OS_ReleaseLockID(sWork_util_file->fe4);
    sWork_util_file->fe4 = 0;
    DWCUtilHeap_FreeAndClear(sWork_util_file);
    sWork_util_file->f0 = 0;
    DWCUtilHeap_FreeAndClear(&sWork_util_file);
}

#pragma thumb reset
