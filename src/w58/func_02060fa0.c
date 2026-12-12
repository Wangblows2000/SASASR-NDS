// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *arc;
    u32 id;
} UnkFileID_02060fa0;

typedef struct {
    u8 data[0x48];
} UnkFile_02060fa0;

typedef struct {
    u8 data[0x14];
} UnkUncomp_02060fa0;

extern u8 data_02118bd0;

BOOL func_020cb2cc(UnkFileID_02060fa0 *id, const char *path);
void func_020cb280(UnkFile_02060fa0 *f);
BOOL func_020cb33c(UnkFile_02060fa0 *f, UnkFileID_02060fa0 id);
void func_020cb628(UnkFile_02060fa0 *f);
s32 func_020cb45c(UnkFile_02060fa0 *f, void *dst, s32 len);
BOOL func_020cb3b8(UnkFile_02060fa0 *f);
void *func_0203803c(s32 heap, u32 size);
void func_020d5bcc(UnkUncomp_02060fa0 *ctx, void *dst, const void *header);
s32 func_020d5d74(UnkUncomp_02060fa0 *ctx, const void *src, u32 len);
void func_020d86f4(void);
void *func_02038338(s32 size);
void func_02038350(void *p);

u32 func_02060fa0(const char *path, void **outBuf, u32 *outSize) {
    UnkFile_02060fa0 file;
    UnkUncomp_02060fa0 ctx;
    u8 buf[0x40];
    UnkFileID_02060fa0 id;
    u32 header;
    s32 n;
    BOOL ok = FALSE;
    u8 *chunk;
    s32 chunkSize;
    BOOL alloced;
    *outBuf = 0;
    *outSize = 0;
    if (!func_020cb2cc(&id, path)) {
        return ok;
    }
    func_020cb280(&file);
    if (func_020cb33c(&file, id)) {
        ok = TRUE;
    }
    if (!ok) {
        return 0;
    }
    func_020cb628(&file);
    func_020cb45c(&file, &header, 4);
    *outSize = header >> 8;
    if (*outSize != 0) {
        *outBuf = func_0203803c(2, *outSize);
        func_020d5bcc(&ctx, *outBuf, &header);
        chunkSize = 0x40;
        alloced = FALSE;
        chunk = buf;
        if (data_02118bd0 != 0) {
            chunk = NULL;
            chunkSize = 0x4000;
            alloced = TRUE;
            while (chunk == NULL && chunkSize > 0x40) {
                chunk = func_02038338(chunkSize);
                if (chunk == NULL) {
                    chunkSize >>= 1;
                }
            }
            if (chunk == NULL) {
                chunk = buf;
                chunkSize = 0x40;
                alloced = FALSE;
            }
        }
        do {
            n = func_020cb45c(&file, chunk, chunkSize);
            if (n <= 0) {
                func_020d86f4();
            }
        } while (func_020d5d74(&ctx, chunk, n) != 0);
        func_020cb3b8(&file);
        if (alloced) {
            func_02038350(chunk);
        }
    }
    return *outSize;
}

#pragma thumb reset
