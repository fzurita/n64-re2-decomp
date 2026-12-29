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
} Elem72e9c;

typedef struct {
    u8 pad[0x2C];
    Elem72e9c *f2c;
} Sub72e9c;

typedef struct {
    u8 pad[0x1827C];
    Sub72e9c *f1827c;
} G800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg72e9c;

extern G800c76b0 D_800c76b0;

s32 func_80072e9c(Arg72e9c *arg0) {
    u8 *p = arg0->f1c;
    D_800c76b0.f1827c->f2c[p[2]].f22[p[3]] = *(u16 *)(p + 4);
    arg0->f1c = p + 6;
    return 1;
}
