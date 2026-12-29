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

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void func_80024d60(void);
extern void func_80026aa8(void);
extern void func_8006b3dc(s32, s32, s32);
extern void func_8006b6b4(void);
extern volatile u8 D_80112780;
extern u8 D_80112968[];

void func_800270a8(void) {
    s32 temp_s3;

    func_80026aa8();
    func_80024d60();
    temp_s3 = os_disable_interrupts();
    D_80112968[0] = 4;
    func_8006b3dc(0, 0, 2);
    D_80112780 = 1;
    func_8006b3dc(1, 0, 1);
    D_80112968[D_80112780] = 1;
    os_enable_interrupts(temp_s3);
    func_8006b6b4();
}
