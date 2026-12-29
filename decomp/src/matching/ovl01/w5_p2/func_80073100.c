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

typedef struct S73100Sub S73100Sub;
struct S73100Sub {
    u8 pad0[4];
    u32 f04;
    u8 pad1[0x1AA - 8];
    u16 f1aa;
    u8 pad2[0x1F2 - 0x1AC];
    s16 f1f2;
    u8 pad3[0x1FE - 0x1F4];
    s16 f1fe;
    u8 pad4[0x254 - 0x200];
    S73100Sub *f254;
    u8 pad5[0x25C - 0x258];
    u8 f25c;
};

typedef struct {
    u8 pad0[0x1C];
    s32 f1c;
    u8 pad1[0x154 - 0x20];
    S73100Sub *f154;
} S73100Arg;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
} S73100Glob;

extern S73100Glob D_800c76b0;

s32 func_80073100(S73100Arg *arg0) {
    S73100Sub *sub = arg0->f154;

    sub->f04 = 0x04060000;
    sub->f25c = 0x92;
    sub->f254 = sub;
    sub->f1aa = (sub->f1aa | 0x5000) & 0xFBFF;
    D_800c76b0.f19a5c &= 0xEFFFFFFF;
    sub->f1f2 = -1;
    sub->f1fe = -1;
    arg0->f1c++;
    return 1;
}
