typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[8];
    s32 f8;
} NodeSub;

typedef struct {
    u8 pad0[8];
    NodeSub *f8;
    u8 padC[4];
} SubElem;

typedef struct {
    s32 count;
    SubElem *items;
} GroupHdr;

typedef struct {
    u8 pad0[0x44];
    s32 *f44;
    u8 pad48[0x18];
    GroupHdr *f60;
    s32 f64;
} S_arg0;

typedef struct RenderNode {
    SubElem *f0;
    struct RenderNode *f4;
    S_arg0 *f8;
    S_arg0 *fC;
    s32 f10;
    s32 f14;
    s32 f18;
} RenderNode;

typedef struct {
    u8 pad0[8];
    RenderNode *head;
    u8 padC[4];
} Bucket10;

typedef struct {
    u8 pad0[8];
    s32 count;
    u8 padC[0x18];
    Bucket10 buckets[128];
} RenderMgr;

extern s32 D_80124830;
extern RenderMgr D_80124858;
extern RenderNode D_8012507c[];

void func_800855d8(S_arg0 *arg0) {
    RenderMgr *mgr = &D_80124858;
    s32 flag0 = D_80124830;
    GroupHdr *hdr = arg0->f60;
    s32 flag1 = flag0 | 0x10;
    s32 n = hdr->count;
    SubElem *sub = hdr->items;

    while (1) {
        s32 idx;
        Bucket10 *bkt;
        RenderNode *node;

        if (--n == -1) {
            break;
        }
        idx = sub->f8->f8;
        bkt = &mgr->buckets[0];
        if (idx >= 0 && arg0->f44 != NULL) {
            bkt = &mgr->buckets[arg0->f44[idx] & 0x7F];
        }
        node = &D_8012507c[mgr->count++];
        node->f4 = bkt->head;
        bkt->head = node;
        node->f0 = sub;
        node->f8 = arg0;
        node->fC = arg0;
        node->f10 = 0;
        if ((u32)(arg0->f64 - 1) < 0xFFFFFFFEU) {
            node->f14 = flag1;
        } else {
            node->f14 = flag0;
        }
        sub++;
    }
}
