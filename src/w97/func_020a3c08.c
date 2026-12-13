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

s32 func_020a79b0(W97Conn **c, W97Buf *b);
s32 func_020a5b34(W97Conn **c, s32 sock, W97Buf *b, s32 *closed, s32 a, const char *tag);
s32 func_020a59c8(W97Conn **c, s32 sock, W97Buf *b, s32 *len, s32 *closed, const char *tag);
BOOL func_020a8c48(W97Conn **c, void **op, s32 id);
s32 func_020a8ca0(W97Conn **c, void *op, char *in);
BOOL func_020abc18(W97Conn **c, char *in, s32 a);
s32 func_020a40c0(W97Conn **c, char *in);
s32 func_020a4abc(W97Conn **c, char *in);
void func_020abca8(char *in, const char *key, char *out, s32 n);
BOOL func_020a8c78(W97Conn **c);

s32 func_020a3c08(W97Conn **conn) {
    void *op;
    s32 len;
    s32 closed = 0;
    W97Conn *o = *conn;
    u32 now = func_0209c198();
    char *next;
    char *in;
    char *str;
    s32 id;
    s32 r;
    BOOL loop;

    do {
        func_020a79b0(conn, &o->outBuf);
        if (o->outBuf.len > 0)
            o->kaTime = now;
        r = func_020a5b34(conn, o->sock, &o->outBuf, &closed, 1, data_02110064);
        if (r != 0)
            return r;
        r = func_020a59c8(conn, o->sock, &o->sockBuf, &len, &closed, data_02110064);
        if (r != 0) {
            if (r == 3) {
                func_020abe6c(conn, 5, data_02110068);
                func_020a5dac(conn, 3, 1);
                return 3;
            }
            return r;
        }
        while ((next = func_020e3a28(o->sockBuf.buffer, data_02110094)) != NULL) {
            o->kaTime = now;
            *next = 0;
            func_0209c578(1, 0, 0x20, data_0211009c, o->sockBuf.buffer);
            len = next - o->sockBuf.buffer;
            if (len > o->inputSize) {
                char *tmp;
                o->inputSize += (len < 0x800) ? 0x800 : len;
                tmp = func_0209c68c(o->input, o->inputSize + 1);
                if (tmp == NULL) {
                    func_020abe88(conn, data_021100a8);
                    return 1;
                }
                o->input = tmp;
            }
            func_020e1294(o->input, o->sockBuf.buffer, len + 1);
            next += 7;
            o->sockBuf.len -= next - o->sockBuf.buffer;
            func_020e12ac(o->sockBuf.buffer, next, o->sockBuf.len + 1);
            in = o->input;
            str = func_020e3a28(in, data_021100b8);
            if (str != NULL) {
                id = func_020e49ac(str + 4);
                if (!func_020a8c48(conn, &op, id)) {
                    func_0209c578(1, 0, 1, data_021100c0, id);
                } else {
                    r = func_020a8ca0(conn, op, o->input);
                    if (r != 0)
                        return r;
                }
            } else {
                if (func_020abc18(conn, in, 1))
                    return 4;
                in = o->input;
                if (func_020e392c(in, data_021100e8, 4) == 0) {
                    r = func_020a40c0(conn, in);
                    if (r != 0)
                        return r;
                } else if (func_020e392c(in, data_021100f0, 4) == 0) {
                } else if (func_020e392c(in, data_021100f8, 4) == 0) {
                    func_020abca8(in, data_021100f8, o->ticket, 0x19);
                } else if (func_020e392c(in, data_02110100, 5) == 0) {
                    r = func_020a4abc(conn, in);
                    if (r != 0)
                        return r;
                } else {
                    func_0209c578(1, 0, 1, data_02110108);
                }
            }
        }
        if (closed && o->connectState != 5) {
            func_020abe6c(conn, 7, data_0211012c);
            func_020a5dac(conn, 3, 1);
            return 0;
        }
        loop = func_020a8c78(conn);
        if (loop)
            func_0209c1d4(10);
    } while (loop);

    if (now - o->kaTime > 120000) {
        func_020a57e0(conn, &o->outBuf, data_02110154);
        o->kaTime = now;
    }
    return 0;
}

#pragma thumb reset
