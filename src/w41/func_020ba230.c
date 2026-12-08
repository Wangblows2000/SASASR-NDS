#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

typedef struct {
    u32 owner;
    s32 state;
    u8 type;
    u8 pad9;
    u16 seq;
    u8 padc[0x10];
    u32 ip;
    u8 pad20[0x28];
    u32 cap;
    u8 *dst;
    u32 got;
} UnkStruct_020ba230_pcb;
typedef struct UnkStruct_020ba230_s {
    u8 pad[0x68];
    struct UnkStruct_020ba230_s *next;
    u8 pad2[0x38];
    UnkStruct_020ba230_pcb *pcb;
} UnkStruct_020ba230_s;
typedef struct { u8 pad[8]; UnkStruct_020ba230_s *list; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d6da8(u32 t);

void func_020ba230(u8 *ip, u8 *icmp, u32 len) {
    s32 en = func_020d83fc();
    UnkStruct_020ba230_s *s;
    UnkStruct_020ba230_pcb *c;
    for (s = data_02129724.list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && c->type == 0xb && (u16)c->owner == *(u16 *)(icmp + 4) &&
            c->seq == *(u16 *)(icmp + 6) && c->got == 0 && c->ip == W41_IPADDR(ip, 0xc)) {
            len -= 8;
            if (len > c->cap) {
                c->got = c->cap;
            } else {
                c->got = len;
            }
            icmp += 8;
            func_020d5368(icmp, c->dst, c->got);
            if (c->state == 3) {
                c->state = 0;
                func_020d6da8(c->owner);
            }
            break;
        }
    }
    func_020d8410(en);
}

#pragma thumb reset
