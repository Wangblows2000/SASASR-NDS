#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x578];
    s32 len;            /* 0x578 */
} Buf_020b1444;

typedef struct {
    u8 keys[0x100];
    s32 count;
} Keys_020b1444;

typedef struct {
    s32 type;           /* 0x00 */
    s32 packet;         /* 0x04 */
    s32 key;            /* 0x08 */
    s32 count;          /* 0x0c */
    s32 item;           /* 0x10 */
    Keys_020b1444 kl;   /* 0x14 */
} State_020b1444;

typedef struct {
    s32 sock;
} Obj_020b1444;

extern char data_02112bdc[];
extern char data_02112c18[];
extern char data_02112c54[];
extern char data_02112c90[];
extern char data_02112ccc[];
extern char data_02112cfc[];
extern char data_02112d28[];

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
BOOL qr_build_split_query_reply(Obj_020b1444 *o, Buf_020b1444 *buf, State_020b1444 *st);
s32 sendto(s32 sock, void *buf, s32 len, s32 flags, void *to, s32 tolen);
void qr_build_query_reply(Obj_020b1444 *o, Buf_020b1444 *buf, s32 n0, u8 *p0, s32 n1, u8 *p1, s32 n2, u8 *p2);

void qr_process_query(Obj_020b1444 *o, Buf_020b1444 *buf, u8 *data, s32 len, void *from) {
    State_020b1444 st;
    u8 n0;
    u8 n1;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 n2;
    u8 flags;

    flags = 0;
    p0 = NULL;
    p1 = NULL;
    p2 = NULL;
    if (len < 3) {
        gsDebugFormat(3, 0, 2, data_02112bdc, len);
        return;
    }
    n0 = *data++;
    len--;
    if (n0 != 0 && n0 != 0xff) {
        p0 = data;
        data += n0;
        len -= n0;
    }
    if (len < 2) {
        gsDebugFormat(3, 0, 2, data_02112c18, len);
        return;
    }
    n1 = *data++;
    len--;
    if (n1 != 0 && n1 != 0xff) {
        p1 = data;
        data += n1;
        len -= n1;
    }
    if (len < 1) {
        gsDebugFormat(3, 0, 2, data_02112c54, len);
        return;
    }
    n2 = *data++;
    len--;
    if (n2 != 0 && n2 != 0xff) {
        p2 = data;
        data += n2;
        len -= n2;
    }
    if (len < 0) {
        gsDebugFormat(3, 0, 2, data_02112c90, len);
        return;
    }
    if (len > 0)
        flags = *data;
    if ((flags & 1) == 1) {
        st.packet = 0;
        st.type = 0;
        st.key = 0;
        st.count = 0;
        st.item = 0;
        st.kl.count = 0;
        gsDebugFormat(3, 0, 0x10, data_02112ccc);
        while (qr_build_split_query_reply(o, buf, &st) == TRUE) {
            sendto(o->sock, buf, buf->len, 0, from, 8);
            buf->len = 5;
            if (st.packet > 7)
                return;
        }
        gsDebugFormat(3, 0, 0x10, data_02112cfc, st.packet);
        return;
    }
    gsDebugFormat(3, 0, 0x10, data_02112d28);
    qr_build_query_reply(o, buf, n0, p0, n1, p1, n2, p2);
    sendto(o->sock, buf, buf->len, 0, from, 8);
}

#pragma thumb reset
