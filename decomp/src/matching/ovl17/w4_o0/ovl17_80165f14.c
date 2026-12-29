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
extern s32 func_80089d54();
extern s32 ovl17_80166248();
extern s32 ovl17_8016703c();
extern s32 ovl17_80167688();
void ovl17_80165f14(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000700;
        (*(s32 *)(arg0)) |= 2;
        ovl17_8016703c(arg0, 0x13, 1);
        ovl17_80166248(arg0);
        ovl17_80167688(arg0, 0x2002, (func_80033604() & 3) + 6);
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x40000) {
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
            temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2D8)));
            if ((temp_v1 >= 9) && ((temp_v1 < 0xB) || (temp_v1 == 0x10))) {
                ovl17_8016703c(arg0, 0, 7);
            }
            (*(s8 *)((s8 *)(arg0) + (0x2D6))) = -1;
            if ((*(u8 *)((s8 *)(arg0) + (0x2DA))) == 0) {
                (*(u8 *)((s8 *)(arg0) + (0x2DA))) = 3U;
                (*(s8 *)((s8 *)(arg0) + (0x2DB))) = 1;
            }
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}
