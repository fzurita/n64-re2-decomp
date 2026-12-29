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

extern s32 ovl30_801650e0();
extern s32 ovl30_80165374();
extern s32 ovl30_80167c1c();
void ovl30_80165094(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl30_801650e0();
    } else {
        ovl30_80165374(arg0);
    }
    ovl30_80167c1c(arg0);
}
