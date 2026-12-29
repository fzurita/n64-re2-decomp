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
extern s32 func_8000cb60(void *, s32, s32);
extern u8 D_80112968[8];
extern s32 D_80139e60;
extern s32 D_80139f30;

void func_8006bfc4(void) {
    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    if (D_80112968[1] != 3) {
        if (D_80139e60 & 0x100) {
            D_80112968[1] = 3;
            D_80139e60 &= ~0x100;
        }
        os_enable_interrupts(temp_a0);
        return;
    }
    os_enable_interrupts(temp_a0);
    func_8000cb60(&D_80139f30, 0, 0);
}
