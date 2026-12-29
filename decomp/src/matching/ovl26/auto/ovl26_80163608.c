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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80089d54();
extern s32 ovl26_80163564();
extern s32 ovl26_80166838();
void ovl26_80163608(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 6) << 0x18) + 0x3F00);
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        ovl26_80163564(arg0);
    }
    func_80032b5c(arg0, 0);
    if ((*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) && ((*(s8 *)((s8 *)(arg0) + (0x206))) == 0)) {
        (*(s8 *)((s8 *)(arg0) + (0x206))) = ovl26_80166838(arg0);
    }
}
