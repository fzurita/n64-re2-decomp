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
    u8 pad8[8];
} GroupElem;

typedef struct {
    u8 pad0[4];
    s32 count;
    GroupElem *groups;
} S_4C;

typedef struct {
    u8 pad0[0x4C];
    S_4C *f4C;
} S_arg0;

extern u16 D_801275c0[];

s32 func_80087868(S_arg0 *arg0, s32 arg1) {
    s32 max_v = 0;
    S_4C *p4c = arg0->f4C;
    s32 n_grp = p4c->count;
    GroupElem *grp = p4c->groups;
    s32 hits = 0;
    s32 thresh;
    s32 n_sub;
    SubElem *sub;

    if (arg1 < 0) {
        thresh = -1;
    } else {
        s32 off = arg1 << 1; thresh = *(u16 *)((u8 *)D_801275c0 + off);
    }
    while (1) {
        if (--n_grp == -1) {
            break;
        }
        sub = grp->items;
        n_sub = grp->count;
        while (1) {
            NodeSub *ns;
            if (--n_sub == -1) {
                break;
            }
            ns = sub->f8;
            if (ns->f8 >= thresh) {
                hits++;
                ns->f8 = -1;
            }
            if (max_v < ns->f8) {
                max_v = ns->f8;
            }
            sub++;
        }
        grp++;
    }
    return hits;
}
