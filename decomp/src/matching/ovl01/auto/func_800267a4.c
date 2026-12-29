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
extern void os_enable_interrupts();
extern u8 D_80112780;
extern u8 D_80112968;
void func_800267a4(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_a0_2;
    u8 *temp_s0;

    temp_a0 = os_disable_interrupts();
    D_80112780 = (u8) arg0;
    temp_s0 = &(&D_80112968)[arg0];
    *temp_s0 = 1;
    os_enable_interrupts(temp_a0);
    ((s32 (*)()) arg1)();
    temp_a0_2 = os_disable_interrupts();
    *temp_s0 = (u8) arg2;
    os_enable_interrupts(temp_a0_2);
}
