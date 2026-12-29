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

extern s32 func_80032bd8();
extern f32 func_80077d18();
extern s32 func_80089d54();
s32 ovl17_80164ccc(s32 arg0, s32 arg1, s32 arg2) {
    s16 temp_a0;
    s32 var_a0;

    func_80032bd8(arg0, 0, (s32) (*(s16 *)((s8 *)(arg0) + (0x1F4))));
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) + 0x200);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 0x200);
    }
    temp_a0 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
    if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_a0) {
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_a0;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x0C000000);
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
            (*(s8 *)((s8 *)(arg0) + (6))) = 2;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09000300;
        }
        var_a0 = 5;
        if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
            var_a0 = 6;
        }
        func_80077d18(var_a0, arg0);
    }
    return func_80089d54(arg0, arg1, arg2, 0x400);
}
