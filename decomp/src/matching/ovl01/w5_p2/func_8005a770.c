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
    u8 f08;
    u8 pad1[0x1AA - 9];
    u16 f1aa;
    u8 pad2[0x234 - 0x1AC];
    u8 *f234;
} S5a770Arg;

typedef struct {
    u32 f00;
    u8 pad0[0x1C - 4];
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad1[0x64 - 0x28];
    void *f64;
    u8 pad2[0x12C - 0x68];
    void *f12c;
} S5a770Sub;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
} S5a770Glob;

extern S5a770Glob D_80110e24;

void func_8005a770(S5a770Arg *arg0) {
    u8 *base = arg0->f234;
    u8 id = arg0->f08;
    void *p1028 = base + 0x1028;
    S5a770Sub *sub = (S5a770Sub *)(base + 0x1780);

    if (id & 1) {
        sub = (S5a770Sub *)(base + 0x1D60);
    }
    if (id == 0xE) {
        sub = (S5a770Sub *)((u8 *)sub + 0x178);
    }
    sub->f64 = base + 0x1060;
    sub->f00 = 0;
    sub->f12c = p1028;
    sub->f1c = 0;
    sub->f20 = 0x96;
    sub->f24 = 0;
    if ((arg0->f1aa & 0xFFF) == 2) {
        S5a770Glob *g = &D_80110e24;
        u8 id2;
        g->f03 |= 0x80;
        id2 = arg0->f08;
        if (id2 == 8 || id2 == 0xA) {
            g->f03 = 3;
        }
    }
}
