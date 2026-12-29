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
    u8 f3;
} Item728ec;

typedef struct {
    u8 pad[0x21818];
    Item728ec items[16];
} G800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg728ec;

extern s32 func_8008c51c(s32);
extern void func_8008c568(void);
extern G800c76b0 D_800c76b0;

s32 func_800728ec(Arg728ec *arg0) {
    u8 *p = arg0->f1c;
    s32 idx;

    arg0->f1c = p + 3;
    idx = func_8008c51c(p[1]);
    if (idx < 0) {
        return 1;
    }
    D_800c76b0.items[idx].f1 -= p[2];
    if (D_800c76b0.items[idx].f1 == 0) {
        D_800c76b0.items[idx].f0 = 0;
        D_800c76b0.items[idx].f1 = 0;
        D_800c76b0.items[idx].f2 = 0;
    }
    func_8008c568();
    return 1;
}
