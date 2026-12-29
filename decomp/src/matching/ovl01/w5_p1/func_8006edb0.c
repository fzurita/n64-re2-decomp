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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad[0x11];
} Elem6edb0;

typedef struct {
    u8 pad[0x28];
    Elem6edb0 *f28;
} Sub6edb0;

typedef struct {
    u8 pad[0x1827C];
    Sub6edb0 *f1827c;
} G800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg6edb0;

extern G800c76b0 D_800c76b0;

s32 func_8006edb0(Arg6edb0 *arg0) {
    Elem6edb0 *p = D_800c76b0.f1827c->f28;
    s32 id = arg0->f1c[1];

    while (p->f2 != id) {
        p++;
    }
    id = arg0->f1c[2];
    p += id;
    p->f0 = arg0->f1c[3];
    arg0->f1c += 4;
    return 1;
}
