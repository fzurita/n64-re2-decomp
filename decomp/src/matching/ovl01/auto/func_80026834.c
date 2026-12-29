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

extern s32 os_disable_interrupts();
extern s32 os_enable_interrupts();
extern u8 D_80112968;
void func_80026834(s32 arg0, u8 arg1) {
    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    (&D_80112968)[arg0] = arg1;
    os_enable_interrupts(temp_a0);
}
