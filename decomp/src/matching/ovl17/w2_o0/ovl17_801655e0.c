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

extern s32 func_80033604();
extern s32 ovl17_80162148();
extern s32 ovl17_8016703c();
void ovl17_801655e0(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    u32 var_s0;
    u8 temp_a3;
    void *temp_s1;
    u8 *p;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s1) + (0x25))) == 0) {
        var_s0 = 0;
        do {
            temp_a1 = (func_80033604() & 0xF) + 3;
            p = (*(u8 **)((s8 *)(arg0) + (0x234)));
            p += temp_a1 * 0x178;
            if ((*(s32 *)p & 0x4B) == 1) {
                ovl17_8016703c(arg0, temp_a1, 5);
            }
            var_s0 += 1;
        } while (var_s0 < 5U);
        (*(u8 *)((s8 *)(temp_s1) + (0x25))) = 0x1EU;
    }
    temp_a3 = (*(u8 *)((s8 *)(temp_s1) + (0x1D)));
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s1) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s1) + (0x1C))) << 8) + temp_a3 + 0x01000000);
    ovl17_80162148(arg0, arg1, arg2, temp_a3);
}
