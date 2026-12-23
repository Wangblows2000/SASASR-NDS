#include <nitro/types.h>

#pragma thumb on

typedef struct Node_020a3f4c {
    u8 pad0[0x1c];
    s32 f1c;
    struct Node_020a3f4c *next;
} Node_020a3f4c;

int gpiCheckConnect(u8 **p);
void msleep(u32 ms);
BOOL gpiFindOperation(u8 **p, Node_020a3f4c **out, s32 a);
int gpiProcessConnectionManager(u8 **p);
int gpiProcessPeers(u8 **p);
int gpiProcessSearches(u8 **p);
void gpiFailedOpCallback(u8 **p, Node_020a3f4c *n);
void gpiRemoveOperation(u8 **p, Node_020a3f4c *n);
int gpiProcessCallbacks(u8 **p, BOOL block);
void gpiDisconnect(u8 **p, s32 a);
int gpiReset(u8 **p);

int gpiProcess(u8 **p, BOOL block) {
    Node_020a3f4c *n;
    s32 *st;
    u8 *o;
    int rc;
    BOOL wait;
    s32 s;
    int r;
    o = *p;
    rc = 0;
    if (*(s32 *)(o + 0x1f4) == 1) {
        st = (s32 *)(o + 0x1f4);
        do {
            rc = gpiCheckConnect(p);
            if (rc == 0 && block && *st == 1)
                wait = TRUE;
            else
                wait = FALSE;
            if (wait)
                msleep(10);
        } while (wait);
        if (rc != 0 && gpiFindOperation(p, &n, 1))
            n->f1c = 4;
    }
    s = *(s32 *)(o + 0x1f4);
    if (s == 3 || s == 2 || s == 5) {
        if (rc == 0)
            rc = gpiProcessConnectionManager(p);
        if (rc == 0)
            rc = gpiProcessPeers(p);
    }
    if (rc == 0)
        rc = gpiProcessSearches(p);
    for (n = *(Node_020a3f4c **)(o + 0x5c4); n != 0;) {
        if (n->f1c != 0) {
            Node_020a3f4c *t;
            gpiFailedOpCallback(p, n);
            t = n;
            n = n->next;
            gpiRemoveOperation(p, t);
        } else {
            n = n->next;
        }
    }
    r = gpiProcessCallbacks(p, block);
    if (r != 0)
        return r;
    if (*(s32 *)(o + 0x5bc) != 0) {
        gpiDisconnect(p, 0);
        gpiReset(p);
    }
    return rc;
}

#pragma thumb reset
