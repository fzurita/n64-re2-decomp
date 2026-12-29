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

extern s32 ovl17_801661b8();
extern s32 ovl17_D_80167fd0;
void ovl17_80165ec8(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ((s32 (*)()) (&ovl17_D_80167fd0)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])();
        return;
    }
    ovl17_801661b8();
}
