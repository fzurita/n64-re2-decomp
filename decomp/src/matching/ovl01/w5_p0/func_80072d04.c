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
    u8 pad[0x22];
    u16 f22[3];
} Elem72d04;

typedef struct {
    u8 pad[0x2C];
    Elem72d04 *f2C;
} Sub72d04;

typedef struct {
    u8 pad0[0x1827C];
    Sub72d04 *f1827C;
    u8 pad1[0x937C];
    s16 f215FC;
} S_800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg72d04;

extern S_800c76b0 D_800c76b0;

s32 func_80072d04(Arg72d04 *arg0) {
    u8 *p = arg0->f1C;
    D_800c76b0.f1827C->f2C[D_800c76b0.f215FC].f22[p[1]] = *(u16 *)(p + 2);
    arg0->f1C = p + 4;
    return 1;
}
