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
extern void ovl30_80167374();
extern u8 ovl30_D_80167db0[];

void ovl30_80165688(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 4) == 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0xF;
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
    } else {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0x2D;
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 8);
    }
}
