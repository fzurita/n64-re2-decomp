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

extern s32 func_80089d54();
extern s32 ovl17_8016753c();
void ovl17_80164aac(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        ovl17_8016753c(arg0);
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80089d54(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        return;
    }
}
