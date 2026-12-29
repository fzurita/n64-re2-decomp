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
extern void func_80007320(s32, s32);
extern s32 func_8000bd80(void *, s32, s32, s32, s32, s32, void *);
extern s32 func_8000c9e0(void *, s32, s32);
extern void func_8000efa0(s32, s32);
extern void func_80011390(void);
extern s32 D_8012baf0;
extern s32 D_8012baf4;
extern s32 D_8012baf8;
extern s32 D_8012bafc;
extern s32 D_8012bcf8;
extern s32 D_8012bd30;

void func_80088764(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp20[6];
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s1;
    u32 var_s0;

    temp_v0 = os_disable_interrupts();
    temp_a1 = D_8012baf8 + 1;
    D_8012baf8 = temp_a1;
    if (D_8012bafc < temp_a1) {
        D_8012bafc = temp_a1;
    }
    os_enable_interrupts(temp_v0);
    func_8000efa0(arg0, arg2);
    var_s1 = 0;
    if (D_8012baf0 != 0) {
        do {
            var_s0 = arg2 - var_s1;
            if ((u32) D_8012baf4 < var_s0) {
                var_s0 = (u32) D_8012baf4;
            }
            func_8000bd80(sp20, 0, 0, arg1 + var_s1, arg0 + var_s1, (s32) var_s0, &D_8012bd30);
            func_8000c9e0(&D_8012bcf8, 0, 1);
            var_s1 += var_s0;
        } while (var_s1 != arg2);
    } else {
        func_8000bd80(sp20, 0, 0, arg1, arg0, arg2, &D_8012bd30);
        func_8000c9e0(&D_8012bcf8, 0, 1);
    }
    func_80007320(arg0, arg2);
    func_80011390();
    temp_a0 = os_disable_interrupts();
    D_8012baf8 -= 1;
    os_enable_interrupts(temp_a0);
}
