// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include "engine/Resource/File.h"
#include "libs/NitroSDK/fs/fs_file.h"

#pragma thumb on

u32 FileReader_LoadByPath(void *self, const char *path, u32 a, u32 b) {
    SpeechQueueEntry id;
    FS_ConvertPathToFileID(&id, path);
    return FileReader_LoadById(self, &id, a, b);
}

#pragma thumb reset
