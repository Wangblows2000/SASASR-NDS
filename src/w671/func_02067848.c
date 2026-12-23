// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 key;
    u8 *src;
    u32 addr;
    u32 size;
    u32 f10;
    u8 f14;
    u8 pad15[3];
} UnkLoad_02067848;
/* One object: a counter store and an array load of the same symbol alias, so each count store stays ahead
 * of the entry address computation (separate globals let the store sink). */
typedef struct {
    u32 plttCount;
    u32 f4;
    u32 freeCount;
    u32 texCount;
    u32 f10[3];
    u32 freeKeys[128];         /* 0x1c */
    UnkLoad_02067848 tex[128]; /* 0x21c */
    UnkLoad_02067848 pltt[1];  /* 0xe1c, real count unknown */
} UnkQueue_02067848;
extern UnkQueue_02067848 data_0211948c;
extern u32 data_021194a8[]; /* data_0211948c.freeKeys, but only matches through its own symbol */
extern s32 data_0210af14;
extern "C" void func_020cf5f8(void);
extern "C" void func_020cf618(const void *src, u32 addr, u32 size);
extern "C" void func_020cf660(void);
extern "C" void func_020cf4c8(void);
extern "C" void func_020cf500(const void *src, u32 addr, u32 size);
extern "C" void func_020cf5c8(void);
#define VCOUNT_02067848 (*(volatile u16 *)0x04000006)
#pragma thumb on
#pragma always_inline on
static inline void Release_02067848(UnkLoad_02067848 *e) {
    if (e->f14) {
        data_021194a8[data_0211948c.freeCount++] = e->key;
    }
}

static inline void Upload_02067848(UnkLoad_02067848 *e) {
    func_020cf618(e->src, e->addr, e->size);
}

extern "C" BOOL func_02067848(void) {
    UnkLoad_02067848 *e;
    u32 sz;
    if (data_0211948c.texCount == 0 && data_0211948c.plttCount == 0) {
        return TRUE;
    }
    if (data_0211948c.plttCount != 0 && VCOUNT_02067848 < data_0210af14) {
        func_020cf5f8();
        while (data_0211948c.plttCount != 0) {
            if (VCOUNT_02067848 >= data_0210af14) {
                break;
            }
            Upload_02067848(&data_0211948c.pltt[--data_0211948c.plttCount]);
            Release_02067848(&data_0211948c.pltt[data_0211948c.plttCount]);
        }
        func_020cf660();
    }
    if (data_0211948c.texCount != 0 && VCOUNT_02067848 < data_0210af14) {
        func_020cf4c8();
        while (data_0211948c.texCount != 0) {
            if (VCOUNT_02067848 >= data_0210af14) {
                break;
            }
            e = &data_0211948c.tex[data_0211948c.texCount - 1];
            while ((sz = e->size) != 0) {
                if (VCOUNT_02067848 >= data_0210af14) {
                    break;
                }
                if (sz > 0x800) {
                    sz = 0x800;
                }
                func_020cf500(e->src, e->addr, sz);
                e->size -= sz;
                if (e->size != 0) {
                    e->src += sz;
                    e->addr += sz;
                }
            }
            if (sz == 0) {
                Release_02067848(&data_0211948c.tex[--data_0211948c.texCount]);
            }
        }
        func_020cf5c8();
    }
    if (data_0211948c.texCount == 0 && data_0211948c.plttCount == 0) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
