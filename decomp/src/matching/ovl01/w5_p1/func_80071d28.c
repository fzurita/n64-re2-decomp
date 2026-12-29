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
    u8 pad[0x268];
    u16 f268;
} Sub71d28;

typedef struct {
    u8 pad0[0x1C];
    u8 *f1c;
    u8 pad1[0x134];
    Sub71d28 *f154;
} Arg71d28;

s32 func_80071d28(Arg71d28 *arg0) {
    u8 *p = arg0->f1c;
    u32 op = p[1];
    u16 val = *(u16 *)(p + 2);

    switch (op) {
    case 0:
        arg0->f154->f268 |= val;
        break;
    case 1:
        arg0->f154->f268 = val;
        break;
    case 2:
        arg0->f154->f268 ^= val;
        break;
    }
    arg0->f1c += 4;
    return 1;
}
