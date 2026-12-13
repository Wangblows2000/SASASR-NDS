#include <nitro/types.h>

#pragma thumb on

typedef struct A { u8 pad[0xc]; void **val; s32 mode; } A;
typedef struct A2 { u8 pad[0xc]; u32 *val; } A2;
typedef struct B { u8 pad[8]; char *str; } B;
extern char data_02109068[];
void func_020d680c(char *dst, const char *fmt, ...);

void func_02055484(s32 p0, A *p1) {
func_020d680c(((B *)p1->val[0])->str, data_02109068, 1, ((A2 *)p1)->val[1], 7);
}

#pragma thumb reset
