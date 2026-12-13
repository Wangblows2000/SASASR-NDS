#include <nitro/types.h>

typedef int (*UnkReadFn_020e4748)(void *ctx, int ch, int op);

extern const u16 data_02102e5c[];
extern const u8 data_02102ddc[];

#pragma thumb on
u64 func_020e4748(int base, int maxWidth, UnkReadFn_020e4748 rd, void *ctx, int *nread, int *neg, int *ovf)
{
    int spaces;
    u64 value;
    u64 limit;
    int state;
    int count;
    int c;

    spaces = 0;
    value = 0;
    limit = 0;
    *ovf = 0;
    *neg = 0;
    state = 1;
    count = 0;

    if (base < 0 || base == 1 || base > 36 || maxWidth < 1) {
        state = 0x40;
    } else {
        count++;
        c = rd(ctx, 0, 0);
    }
    if (base != 0)
        limit = 0xffffffffffffffffULL / base;

    while (count <= maxWidth && c != -1 && !(state & 0x60)) {
        switch (state) {
        case 1:
            if (((u32)c >= 0x80 ? 0 : (data_02102e5c[c] & 0x100))) {
                c = rd(ctx, 0, 0);
                spaces++;
                break;
            }
            if (c == '+') {
                count++;
                c = rd(ctx, 0, 0);
            } else if (c == '-') {
                count++;
                c = rd(ctx, 0, 0);
                *neg = 1;
            }
            state = 2;
            break;
        case 2:
            if ((base == 0 || base == 16) && c == '0') {
                state = 4;
                goto next;
            }
            state = 8;
            break;
        case 4:
            if (c == 'X' || c == 'x') {
                base = 16;
                state = 8;
                goto next;
            }
            if (base == 0)
                base = 8;
            state = 0x10;
            break;
        case 8:
        case 0x10:
            if (base == 0)
                base = 10;
            if (limit == 0)
                limit = 0xffffffffffffffffULL / base;
            if (((u32)c >= 0x80 ? 0 : (data_02102e5c[c] & 8))) {
                c -= '0';
                if (c >= base) {
                    if (state == 0x10)
                        state = 0x20;
                    else
                        state = 0x40;
                    c += '0';
                    break;
                }
            } else if (!((u32)c >= 0x80 ? 0 : (data_02102e5c[c] & 1))
                       || ((u32)c >= 0x80 ? c : data_02102ddc[c]) - 0x37 >= base) {
                if (state == 0x10)
                    state = 0x20;
                else
                    state = 0x40;
                break;
            } else {
                c = ((c < 0 || c >= 0x80) ? c : data_02102ddc[c]) - 0x37;
            }
            if (value > limit)
                *ovf = 1;
            value *= base;
            if (c > 0xffffffffffffffffULL - value)
                *ovf = 1;
            value += c;
            state = 0x10;
        next:
            count++;
            c = rd(ctx, 0, 0);
            break;
        }
    }

    if (!(state & 0x34)) {
        value = 0;
        *nread = 0;
    } else {
        *nread = count - 1 + spaces;
    }
    rd(ctx, c, 1);
    return value;
}
#pragma thumb reset
