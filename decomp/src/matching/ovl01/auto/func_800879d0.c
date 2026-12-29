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

extern s32 func_800066f0();
extern s32 func_8000c9e0();
extern s32 func_8000cb60();
extern s32 D_8013a2f0;
void func_800879d0(void *arg0) {
    func_800066f0(&D_8013a2f0);
    func_8000c9e0(&D_8013a2f0, 0, 1);
    func_8000cb60((*(s32 *)((s8 *)(arg0) + (4))), (*(s32 *)(arg0)), 0);
}
