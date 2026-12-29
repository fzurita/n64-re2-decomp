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
    u8 pad0[4];
    s32 count;
    u16 f8;
    u16 fA;
    s32 fC;
} CollElem;

typedef struct {
    u8 pad0[0x20];
    CollElem *f20;
} S_1827C;

typedef struct {
    u8 pad0[0x1827C];
    S_1827C *f1827C;
    u8 pad18280[0x1738];
    CollElem *f199B8[33];
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

void func_8006b28c(s32 arg0, s32 arg1, s32 arg2) {
    S_800c76b0 *g = &D_800c76b0;
    CollElem **dst = g->f199B8;
    CollElem *p;
    CollElem *end;
    s32 cnt;

    *dst = NULL;
    p = g->f1827C->f20;
    cnt = 0;
    end = p + p->count;
    goto next;
loop:
    if ((p->fA & arg0) && (p->f8 & arg1) && (p->fC & arg2)) {
        *dst++ = p;
        cnt++;
        *dst = NULL;
        if (cnt == 0x20) {
            return;
        }
    }
next:
    p++;
    if (p != end) {
        goto loop;
    }
}
