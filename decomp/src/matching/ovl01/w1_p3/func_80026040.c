typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { u8 pad[0x16]; s8 f16; s8 f17; } S_4eb8;
extern void func_80025a60(void);
extern S_4eb8 D_800c4eb8;
extern S_4eb8 D_800c4f08;
void func_80026040(void) {
    D_800c4f08.f17 = 2;
    D_800c4eb8.f17 = 2;
    D_800c4f08.f16 = 0;
    D_800c4eb8.f16 = 0;
    func_80025a60();
}