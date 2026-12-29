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

extern s32 func_8002857c();
s32 func_80028780(void *arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;

    temp_v1 = (*(s32 *)((s8 *)(arg0) + (0x10)));
    if (temp_v1 == 0xC8) {
        (*(s32 (**)())((s8 *)((*(s32 **)(arg0))) + (0x10)))();
        (*(s32 (**)(void *))((*(s32 **)((s8 *)(arg0) + (0x174)))))(arg0);
        (*(s32 (**)(void *))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x14)))) + (8)))(arg0);
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0xC9;
    } else if (temp_v1 != 0xC9) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
    }
    temp_v0 = (*(s32 (**)(void *))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (4)))(arg0);
    switch (temp_v0) {
    case 0:
        func_8002857c(arg0);
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0xCA;
        break;
    case 1:
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (0x54))) != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x33;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
        if (arg1 != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x2B;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0xC8;
        break;
    case 2:
        break;
    }
    return temp_v0;
}
