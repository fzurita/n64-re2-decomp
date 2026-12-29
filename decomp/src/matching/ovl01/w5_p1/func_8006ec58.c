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
    u8 pad[0x19A5C];
    s32 f19a5c;
} G800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg6ec58;

extern G800c76b0 D_800c76b0;

s32 func_8006ec58(Arg6ec58 *arg0) {
    if (arg0->f1c[1] == 1) {
        D_800c76b0.f19a5c &= ~0x100;
    } else {
        D_800c76b0.f19a5c |= 0x100;
    }
    arg0->f1c += 2;
    return 1;
}
