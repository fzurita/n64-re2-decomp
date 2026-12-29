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
extern s32 ovl17_801658fc();
extern s32 ovl17_80166248();
extern s32 ovl17_8016703c();
extern s32 ovl17_80167688();
void ovl17_80166038(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl17_8016703c(arg0, 0x13, 1);
        ovl17_80166248(arg0);
        ovl17_80167688(arg0, 0x2004, (func_80033604() & 3) + 6);
    }
    ovl17_801658fc(arg0, arg1, arg2);
}
