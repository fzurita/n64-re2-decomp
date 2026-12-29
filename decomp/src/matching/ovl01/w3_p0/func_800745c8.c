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
    s32 f19A5C;
    s32 f19A60;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 pad[0x43];
    s32 f44;
} S_80131780;

extern S_800c76b0 D_800c76b0;
extern u8 D_8012bfa8;
extern S_80131780 D_80131780;

s32 func_800745c8(void) {
    D_8012bfa8 = 0;
    D_80131780.f0 = 1;
    D_80131780.f44 = D_800c76b0.f19A60;
    D_800c76b0.f19A5C |= 0x8000;
    return 0;
}
