// bss: 0x02117838-0x02117844
#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_0210817c;

extern UnkStruct_0210817c data_0210817c;
typedef struct {
    u32 f0;
    UnkStruct_wlobj *f4;
    u32 f8;
} UnkStruct_02117838;

UnkStruct_02117838 data_02117838 = {0};
extern u8 data_021081e4;
extern u8 data_021081ec;
extern u8 data_021081c4;
extern u8 data_021081d0;
extern u8 data_021081f4;
void func_02044924(void);
void func_02044a4c(void);
void func_0204494c(void);
void func_02044a20(void);
void func_02092444(s32 a, void *b, u32 c);
void func_02092380(s32 a, void *b, void *c);
BOOL func_02091330(s32 a, u8 b, void *c, void (*d)(void), u32 e, void (*f)(void), u32 g, void (*h)(void), u32 i, void (*j)(void), u32 k, u32 l);
BOOL func_02044088(UnkStruct_wlobj *p);
void func_02044104(UnkStruct_wlobj *p);

void func_02044950(UnkStruct_wlobj *p, u8 *arg) {
    p->f31a8 = 0;
    func_02092444(0, &data_021081e4, data_0210817c.f4);
    data_02117838.f8 = *(vu32 *)0x02fffc3c;
    func_02092380(0, &data_021081ec, &data_02117838.f8);
    func_02092380(0, &data_021081c4, &data_02117838);
    func_02092444(0, &data_021081d0, data_0210817c.f0);
    if (!func_02091330(2, *arg, &data_021081f4, func_02044a20, 0, func_02044924, 0, func_02044a4c, 0, func_0204494c, 0, 0)) {
        if (func_02044088(p)) {
            func_02044104(p);
        }
        return;
    }
    p->f10 = 6;
    if (func_02044088(p)) {
        func_02044104(p);
    }
}

#pragma thumb reset
