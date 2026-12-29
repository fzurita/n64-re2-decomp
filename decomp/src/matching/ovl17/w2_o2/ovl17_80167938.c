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

extern f32 func_80077d18();
extern u8 ovl17_D_80168038[];
void ovl17_80167938(void *arg0) {
    s32 var_a0;

    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x100000) {
        var_a0 = 0xA;
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
            var_a0 = ovl17_D_80168038[(*(u8 *)((s8 *)(arg0) + (0x2D4)))];
        }
        func_80077d18(var_a0, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2D4))) = (u8) (((*(u8 *)((s8 *)(arg0) + (0x2D4))) + 1) % 3);
    }
}
