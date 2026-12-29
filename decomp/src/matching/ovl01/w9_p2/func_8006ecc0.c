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

extern void func_80083c14(s32);

typedef struct {
    u8 pad0[2];
    u8 a;
    u8 b;
    u8 pad4[0x10];
} Entry20;

typedef struct {
    u8 pad0[0x28];
    Entry20 *f28;
} Sub_1827C;

typedef struct {
    u8 pad0[2];
    u8 f2;
} Sub_18294;

typedef struct {
    u8 pad0[0x1827C];
    Sub_1827C *f1827C;
    u8 pad18280[0x14];
    Sub_18294 *f18294;
    u8 pad18298[0x17A4];
    u32 f19A3C;
} S_800c76b0;

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Arg_6ecc0;

extern S_800c76b0 D_800c76b0;

s32 func_8006ecc0(Arg_6ecc0 *arg0) {
    u8 *cmd = arg0->f1C;
    Entry20 *p = D_800c76b0.f1827C->f28;
    s32 a2 = cmd[1];
    s32 a1 = cmd[2];

    while (p->a != 0xFF) {
        if (p->a == a2) {
            p->a = a1;
        } else if (p->a == a1) {
            p->a = a2;
        }
        if (p->b == a2) {
            p->b = a1;
        } else if (p->b == a1) {
            p->b = a2;
        }
        p++;
    }
    if (!(D_800c76b0.f19A3C & 0x02000000) && D_800c76b0.f18294->f2 == a2) {
        func_80083c14(a1);
    }
    arg0->f1C += 3;
    return 1;
}
