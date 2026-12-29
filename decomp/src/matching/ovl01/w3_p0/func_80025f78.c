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
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s32 f10;
    u8 pad0[2];
    s8 f16;
    s8 f17;
    u8 pad1[4];
    s16 f1C;
    s16 f1E;
    s32 f20;
} S_buf;

typedef struct {
    u8 pad[0x14];
    s32 f14;
    s32 f18;
} Arg2;

extern S_buf D_800c4eb8;
extern S_buf D_800c4f08;
extern s32 D_800c4f34;
extern s32 D_800c4f4c;
extern s32 D_800c56e8;

void func_80025f78(u16 arg0, u16 arg1, Arg2 *arg2) {
    S_buf *p;

    if (arg0 != 0) {
        p = &D_800c4f08;
        D_800c4f4c = arg2->f18;
    } else {
        p = &D_800c4eb8;
        D_800c4f34 = arg2->f18;
        D_800c56e8 = arg2->f14;
    }
    p->f10 = arg2->f14;
    p->f16 = arg1;
    if (arg1 == 0) {
        p->f17 = 2;
    } else if (arg1 == 2) {
        p->f17 = 1;
    }
    D_800c4f08.f1E = 0x400;
    D_800c4eb8.f1E = 0x400;
    D_800c4f08.f1C = 0x400;
    D_800c4eb8.f1C = 0x400;
    D_800c4f08.f20 = 0;
    D_800c4eb8.f20 = 0;
    D_800c4f08.f2 = 0x500;
    D_800c4eb8.f2 = 0x500;
    D_800c4f08.fE = 0x3C0;
    D_800c4eb8.fE = 0x3C0;
    D_800c4f08.fA = 0x3C0;
    D_800c4eb8.fA = 0x3C0;
    D_800c4f08.f6 = 0x500;
    D_800c4eb8.f6 = 0x500;
}
