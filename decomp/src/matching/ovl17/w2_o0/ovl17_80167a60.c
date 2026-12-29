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
extern s32 ovl17_8016703c();
extern u8 ovl17_D_8016803c[];
void ovl17_80167a60(void *arg0) {
    u32 var_s0;
    u8 temp_a1;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (0x2D7))) != 0) {
        if ((--(*(u8 *)((s8 *)(arg0) + (0x2D7)))) & 1) {
            for (var_s0 = 0; var_s0 < 3U; var_s0++) {
                temp_a1 = ovl17_D_8016803c[func_80033604() & 7];
                p = (*(u8 **)((s8 *)(arg0) + (0x234)));
                p += temp_a1 * 0x178;
                if ((*(s32 *)p & 0x4B) == 1) {
                    ovl17_8016703c(arg0, temp_a1, 9);
                }
            }
        }
    }
}
