#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

extern char data_02110064[];
extern char data_02110068[];
extern char data_02110094[];
extern char data_0211009c[];
extern char data_021100a8[];
extern char data_021100b8[];
extern char data_021100c0[];
extern char data_021100e8[];
extern char data_021100f0[];
extern char data_021100f8[];
extern char data_02110100[];
extern char data_02110108[];
extern char data_0211012c[];
extern char data_02110154[];

s32 gpiAddLocalInfo(W97Conn **c, W97Buf *b);
s32 gpiSendFromBuffer(W97Conn **c, s32 sock, W97Buf *b, s32 *closed, s32 a, const char *tag);
s32 gpiRecvToBuffer(W97Conn **c, s32 sock, W97Buf *b, s32 *len, s32 *closed, const char *tag);
BOOL gpiFindOperation(W97Conn **c, void **op, s32 id);
s32 gpiProcessOperation(W97Conn **c, void *op, char *in);
BOOL gpiCheckForError(W97Conn **c, char *in, s32 a);
s32 gpiProcessRecvBuddyMessage(W97Conn **c, char *in);
s32 gpiProcessRecvBuddyStatusInfo(W97Conn **c, char *in);
void gpiValueForKey(char *in, const char *key, char *out, s32 n);
BOOL gpiOperationsAreBlocking(W97Conn **c);

s32 gpiProcessConnectionManager(W97Conn **conn) {
    void *op;
    s32 len;
    s32 closed = 0;
    W97Conn *o = *conn;
    u32 now = current_time();
    char *next;
    char *in;
    char *str;
    s32 id;
    s32 r;
    BOOL loop;

    do {
        gpiAddLocalInfo(conn, &o->outBuf);
        if (o->outBuf.len > 0)
            o->kaTime = now;
        r = gpiSendFromBuffer(conn, o->sock, &o->outBuf, &closed, 1, data_02110064);
        if (r != 0)
            return r;
        r = gpiRecvToBuffer(conn, o->sock, &o->sockBuf, &len, &closed, data_02110064);
        if (r != 0) {
            if (r == 3) {
                gpiSetError(conn, 5, data_02110068);
                gpiCallErrorCallback(conn, 3, 1);
                return 3;
            }
            return r;
        }
        while ((next = strstr(o->sockBuf.buffer, data_02110094)) != NULL) {
            o->kaTime = now;
            *next = 0;
            gsDebugFormat(1, 0, 0x20, data_0211009c, o->sockBuf.buffer);
            len = next - o->sockBuf.buffer;
            if (len > o->inputSize) {
                char *tmp;
                o->inputSize += (len < 0x800) ? 0x800 : len;
                tmp = gsirealloc(o->input, o->inputSize + 1);
                if (tmp == NULL) {
                    gpiSetErrorString(conn, data_021100a8);
                    return 1;
                }
                o->input = tmp;
            }
            memcpy(o->input, o->sockBuf.buffer, len + 1);
            next += 7;
            o->sockBuf.len -= next - o->sockBuf.buffer;
            memmove(o->sockBuf.buffer, next, o->sockBuf.len + 1);
            in = o->input;
            str = strstr(in, data_021100b8);
            if (str != NULL) {
                id = atoi(str + 4);
                if (!gpiFindOperation(conn, &op, id)) {
                    gsDebugFormat(1, 0, 1, data_021100c0, id);
                } else {
                    r = gpiProcessOperation(conn, op, o->input);
                    if (r != 0)
                        return r;
                }
            } else {
                if (gpiCheckForError(conn, in, 1))
                    return 4;
                in = o->input;
                if (strncmp(in, data_021100e8, 4) == 0) {
                    r = gpiProcessRecvBuddyMessage(conn, in);
                    if (r != 0)
                        return r;
                } else if (strncmp(in, data_021100f0, 4) == 0) {
                } else if (strncmp(in, data_021100f8, 4) == 0) {
                    gpiValueForKey(in, data_021100f8, o->ticket, 0x19);
                } else if (strncmp(in, data_02110100, 5) == 0) {
                    r = gpiProcessRecvBuddyStatusInfo(conn, in);
                    if (r != 0)
                        return r;
                } else {
                    gsDebugFormat(1, 0, 1, data_02110108);
                }
            }
        }
        if (closed && o->connectState != 5) {
            gpiSetError(conn, 7, data_0211012c);
            gpiCallErrorCallback(conn, 3, 1);
            return 0;
        }
        loop = gpiOperationsAreBlocking(conn);
        if (loop)
            msleep(10);
    } while (loop);

    if (now - o->kaTime > 120000) {
        gpiAppendStringToBuffer(conn, &o->outBuf, data_02110154);
        o->kaTime = now;
    }
    return 0;
}

#pragma thumb reset
