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
} S6eb80;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S6eb80Arg;

extern s32 func_8006ebec();
extern S6eb80 D_800c76b0;
extern u8 D_80114f35;

s32 func_8006eb80(S6eb80Arg *arg0) {
    func_8006ebec(D_80114f35);
    D_800c76b0.f19a5c = (D_800c76b0.f19a5c | 0x100000) & ~0x100;
    arg0->f1c++;
    if (((u32)arg0 << 1) & 1U) {
        arg0->f1c = (u8 *)arg0;
    }
    return 1;
}
