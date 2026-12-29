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
    u8 pad0[0x1C];
    u8 *f1c;
    u8 pad1[0x134];
    s32 f154;
} S70474;

extern void func_8006e838(s32, s32, s32);
extern s32 func_800704e0(s32, s32);
extern s16 D_800e8c78[];

s32 func_80070474(S70474 *arg0) {
    s32 tmp = func_800704e0(arg0->f154, arg0->f1c[2]);
    func_8006e838(arg0->f1c[1], tmp, D_800e8c78[arg0->f1c[3]]);
    arg0->f1c += 4;
    return 1;
}
