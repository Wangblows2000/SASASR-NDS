#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } Hash_0202fdf4;
extern void *data_027e0060;
extern char data_02106c70[];
extern char data_02106c78[];
extern char data_02106c68[];
extern char data_02106cb4[];
extern char data_02106c80[];
extern char data_02106c90[];
extern char data_02106cf4[];
extern char data_02106cc0[];
extern char data_02106d48[];
extern char data_02106c88[];
extern char data_02106d14[];
extern char data_02106d04[];
extern char data_02106c60[];
extern char data_02106c58[];
extern char data_02106ce4[];
extern char data_02106ccc[];
extern char data_02106cd8[];
extern char data_02106d34[];
extern char data_02106ca8[];
extern char data_02106c9c[];
void func_02030060(void);
void func_02030078(void);
void func_02030090(void);
void func_020300b8(void);
void func_020300f0(void);
void func_0203010c(void);
void func_02030128(void);
void func_02030144(void);
void func_02030160(void);
void func_0203017c(void);
void func_020301ac(void);
void func_020301c8(void);
void func_020301e4(void);
void func_02030200(void);
void func_02030230(void);
void func_02030254(void);
void func_02030270(void);
void func_0203028c(void);
void func_020302b0(void);
void func_020302cc(void);
u32 func_0203b000(Hash_0202fdf4 *h, const char *s);
void func_0200f7f0(void *, Hash_0202fdf4, void (*)(void), BOOL);

static inline void Reg_0202fdf4(const char *s, void (*fn)(void), BOOL flag) {
    Hash_0202fdf4 h;
    h.v = func_0203b000(&h, s);
    func_0200f7f0(data_027e0060, h, fn, flag);
}

void func_0202fdf4(void) {
    Reg_0202fdf4(data_02106c70, func_02030060, FALSE);
    Reg_0202fdf4(data_02106c78, func_02030078, FALSE);
    Reg_0202fdf4(data_02106c68, func_02030090, FALSE);
    Reg_0202fdf4(data_02106cb4, func_020300b8, FALSE);
    Reg_0202fdf4(data_02106c80, func_020300f0, FALSE);
    Reg_0202fdf4(data_02106c90, func_0203010c, FALSE);
    Reg_0202fdf4(data_02106cf4, func_02030128, TRUE);
    Reg_0202fdf4(data_02106cc0, func_02030144, TRUE);
    Reg_0202fdf4(data_02106d48, func_02030160, TRUE);
    Reg_0202fdf4(data_02106c88, func_0203017c, FALSE);
    Reg_0202fdf4(data_02106d14, func_020301ac, TRUE);
    Reg_0202fdf4(data_02106d04, func_020301c8, TRUE);
    Reg_0202fdf4(data_02106c60, func_020301e4, FALSE);
    Reg_0202fdf4(data_02106c58, func_02030200, FALSE);
    Reg_0202fdf4(data_02106ce4, func_02030230, TRUE);
    Reg_0202fdf4(data_02106ccc, func_02030254, TRUE);
    Reg_0202fdf4(data_02106cd8, func_02030270, FALSE);
    Reg_0202fdf4(data_02106d34, func_0203028c, FALSE);
    Reg_0202fdf4(data_02106ca8, func_020302b0, FALSE);
    Reg_0202fdf4(data_02106c9c, func_020302cc, FALSE);
}
#pragma thumb reset
