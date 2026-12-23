#include <nitro/types.h>

#pragma thumb on

void *DWCUtil_LocalizePath(void *name);
void *DWCUtilFile_Load(void *file, u32 *size, int align);
void DC_FlushRange(void *buf, u32 size);
void DWCUtilFile_Unload(void *buf);

void DWCUtil_LoadGraphic(void *name, void (*load)(void *buf, int offs, u32 size)) {
    u32 size;
    void *buf = DWCUtilFile_Load(DWCUtil_LocalizePath(name), &size, 4);
    DC_FlushRange(buf, size);
    load(buf, 0, size);
    DWCUtilFile_Unload(buf);
}

#pragma thumb reset
