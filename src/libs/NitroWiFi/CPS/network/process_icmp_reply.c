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
extern UnkStruct_02129724 OSi_ThreadInfo;
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void OS_WakeupThreadDirect(u32 t);

void process_icmp_reply(u8 *ip, u8 *icmp, u32 len) {
    s32 en = OS_DisableInterrupts();
    UnkStruct_020ba230_s *s;
    UnkStruct_020ba230_pcb *c;
    for (s = OSi_ThreadInfo.list; s != 0; s = s->next) {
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
            MI_CpuCopy(icmp, c->dst, c->got);
            if (c->state == 3) {
                c->state = 0;
                OS_WakeupThreadDirect(c->owner);
            }
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
