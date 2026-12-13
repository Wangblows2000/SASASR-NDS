#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u16 state;
    u8 pad[2000 - 2];
} UnkStruct_02047af0;

s32 func_02040d80(u32 h);
void func_020d8488(void);
void func_02042244(u32 h);
u32 func_020de5c0(void);
s32 func_020de6e8(void *p);
s32 func_020df26c(void (*cb)(void));
s32 func_020def2c(void (*cb)(void), u32 a);
s32 func_020decfc(void (*cb)(void));
s32 func_020deb2c(void (*cb)(void));
s32 func_020deadc(void (*cb)(void));
s32 func_020deba4(void (*cb)(void));
void func_020d6ec8(u32 ms);
void func_020d86f4(void);
void func_02043608(void *p, u32 a);
void func_020de0cc(void);
void func_02047cfc(void);
void func_02047ca0(void);
void func_02047d58(void);
void func_02047db4(void);
void func_02047e1c(void);
void func_02047e84(void);

void func_02047af0(UnkStruct_wlhost *p) {
    UnkStruct_02047af0 st;
    s32 r;
    s32 i;

    if (p->f31dc != 0) {
        while (func_02040d80(p->f31dc)) {
            func_020d8488();
        }
    }
    func_02042244(p->h);
    func_020de5c0();
    st.state = 0;
    func_020de6e8(&st);
    p->f31d4 = 1;
    if (st.state != 0) {
        do {
            switch (st.state) {
            case 9:
                if (func_020de5c0()) {
                    r = func_020def2c(func_02047ca0, func_020de5c0());
                } else {
                    r = func_020df26c(func_02047cfc);
                }
                break;
            case 7:
                if (func_020de5c0()) {
                    r = func_020def2c(func_02047ca0, func_020de5c0());
                } else {
                    r = func_020decfc(func_02047d58);
                }
                break;
            case 2:
                r = func_020deb2c(func_02047db4);
                break;
            case 1:
                r = func_020deadc(func_02047e1c);
                break;
            default:
                r = func_020deba4(func_02047e84);
                break;
            }
            if (r != 2) {
                LatchHostError(p, r);
                i = 0;
                while (r == 8) {
                    func_020d6ec8(500);
                    r = func_020deba4(func_02047e84);
                    if (++i > 10) {
                        func_020d86f4();
                    }
                }
                if (r != 2) {
                    r = func_020deba4(func_02047e84);
                }
            }
            if (r == 2) {
                func_02043608(p, 1);
            } else {
                func_020d6ec8(160);
            }
            st.state = 0;
            if (func_020de6e8(&st) != 0) {
                break;
            }
        } while (st.state != 0);
    }
    if (st.state == 0) {
        p->f31d6 = 0;
        func_020de0cc();
    }
    p->f31d5 = 1;
}

#pragma thumb reset
