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

extern void ovl30_80167374();
extern s16 ovl30_D_80167d6c[][2];
extern void (*ovl30_D_80167e1c[])();
void ovl30_8016326c(void *arg0) {
    s32 temp_s1;

    ovl30_D_80167e1c[(*(u8 *)((s8 *)(arg0) + (6)))](arg0);
    do {
        temp_s1 = ovl30_D_80167d6c[(*(s16 *)((s8 *)(arg0) + (0x2B6)))][0];
    } while (0);
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        u8 a = temp_s1 + 1;
        ovl30_80167374(arg0, a, 1);
        ovl30_80167374(arg0, (temp_s1 + 3) & 0xFF, 1);
        do {
            do {
                do {
                    do {
                        (*(s8 *)((s8 *)(arg0) + (0x207)))--;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
    }
}
