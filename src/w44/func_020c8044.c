#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u32 dataOfs;
} UnkSeq_020c8044;

typedef struct {
    u8 pad0[6];
    u8 vol;
    u8 prio;
} UnkSeqInfo_020c8044;

void *func_020c699c(void *handle, int heapIdx, int prio);
void *func_020c6a84(int heapIdx, void *player);
int func_020c7a6c(u32 bank, u32 flags, void *heap, u32 b, void **out);
int func_020c7a1c(int idx, u32 flags, void *heap, u32 b, void **out);
void func_020c6a04(void *player);
void func_020c6a0c(void *player, void *data, u32 ofs, void *bank);
void func_020c678c(void *handle, u32 vol);
void func_020c679c(void *handle, u32 prio);
void func_020c67d8(void *handle, int idx);

BOOL func_020c8044(void *handle, int heapIdx, u32 bankIdx, int prio, UnkSeqInfo_020c8044 *info, int seqIdx) {
    UnkSeq_020c8044 *seq;
    void *bank;
    void *heap;
    void *p = func_020c699c(handle, heapIdx, prio);
    if (p == NULL) {
        return FALSE;
    }
    heap = func_020c6a84(heapIdx, p);
    if (func_020c7a6c(bankIdx, 6, heap, 0, &bank) != 0) {
        func_020c6a04(p);
        return FALSE;
    }
    if (func_020c7a1c(seqIdx, 1, heap, 0, (void **)&seq) != 0) {
        func_020c6a04(p);
        return FALSE;
    }
    func_020c6a0c(p, (u8 *)seq + seq->dataOfs, 0, bank);
    func_020c678c(handle, info->vol);
    func_020c679c(handle, info->prio);
    func_020c67d8(handle, seqIdx);
    return TRUE;
}

#pragma thumb reset
