/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 decrypt_premaster_secret();
s32 create_master_secret();
s32 cache_session();
s32 create_key_block();

void rcv_client_key_exchange(s32 p0, s32 p1) {
    decrypt_premaster_secret(p0, p1, *(u32 *)((u8 *)p0 + 0x81c));
    create_master_secret(p0);
    cache_session(p0, 0, 0);
    create_key_block(p0);
    *(u8 *)((u8 *)p0 + 0x455) = 5;
}

#pragma thumb reset
