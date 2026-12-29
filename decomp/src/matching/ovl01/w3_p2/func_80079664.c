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
    s32 m[8];
} Mat32;

typedef struct {
    u8 pad0[8];
    Mat32 src;
    u8 pad1[0x15E8];
    Mat32 dst;
} Sub79664;

typedef struct {
    u8 pad[0x234];
    Sub79664 *f234;
} Arg79664;

extern s32 func_8007aa2c(Arg79664 *);

s32 func_80079664(Arg79664 *arg0) {
    Sub79664 *p = arg0->f234;
    p->dst = p->src;
    return func_8007aa2c(arg0);
}
