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

extern s32 func_80033648();
extern s32 func_80089d54();
extern s32 ovl27_801624a4();
extern s32 ovl27_80163a30();
void ovl27_801623c4(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;
    s32 temp_s2;

    (*(s16 *)((s8 *)(arg0) + (0x2BC))) = (s16) ((*(u16 *)((s8 *)(arg0) + (0x1F6))) - (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x250)))) + (0x66))));
    temp_s2 = func_80089d54(arg0, arg1, arg2, 0x200);
    func_80033648(arg0);
    temp_s1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if ((temp_s1 & 0x20000) && ((*(u8 *)((s8 *)(arg0) + (0x2C5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = ovl27_80163a30(arg0, 5);
    }
    if (!(temp_s1 & 0x10000)) {
        (*(s16 *)((s8 *)(arg0) + (0x2C2))) = (*(s16 *)((s8 *)(arg0) + (0x2C2))) + (((*(u8 *)((s8 *)(arg0) + (0x2B5))) & 1) ? -0x14 : 0x14);
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x2C2))) = (*(s16 *)((s8 *)(arg0) + (0x2C2))) + (((*(u8 *)((s8 *)(arg0) + (0x2B5))) & 1) ? 0x14 : -0x14);
    }
    if (temp_s2 != 0) {
        ovl27_801624a4(arg0);
    }
}
