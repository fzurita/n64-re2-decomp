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
extern s32 ovl17_80164a78();
extern s32 ovl17_8016703c();
void ovl17_80165260(void *arg0) {
    s32 temp_a1;
    u32 var_s0;

    (*(s8 *)((s8 *)(arg0) + (5))) = 7;
    ovl17_80164a78();
    for (var_s0 = 0; var_s0 < (u32)(2 - (((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3) & 0xFF)); var_s0++) {
        temp_a1 = (func_80033604() & 0xF) + 3;
        { u8 *p = *(u8 **)((s8 *)(arg0) + (0x234)); p += temp_a1 * 0x178; if (((*(s32 *)p) & 0x4B) == 1) { ovl17_8016703c(arg0, temp_a1, 5); } }
    }
}
