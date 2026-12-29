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
extern s32 func_80033648();
extern s32 func_80089d54();
s32 ovl30_80162314(s32 arg0, s32 arg1, s32 arg2) {
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80032b5c(arg0, 0);
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 2) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    return func_80033648(arg0);
}
