typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { s32 f0; u8 pad[0x10]; s32 f14; } S_768c;
typedef struct { s32 f0; S_768c *f4; } S_7678;
extern void func_800879a0(S_7678 *);
extern s32 D_800c52c8;
extern S_7678 D_800c7678;
extern S_768c D_800c768c;
void func_80025f34(void) {
    D_800c768c.f14 = 0;
    D_800c7678.f0 = 3;
    D_800c7678.f4 = &D_800c768c;
    D_800c768c.f0 = D_800c52c8;
    func_800879a0(&D_800c7678);
}
