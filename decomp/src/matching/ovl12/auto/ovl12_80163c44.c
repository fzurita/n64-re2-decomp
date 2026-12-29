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
s32 ovl12_80163c44(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        func_800334c8(arg0, arg1, arg2, 0);
        temp_s0 = func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if (temp_s0 != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x19001F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
        }
    } else {
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
            if ((temp_v0 << 0x10) == 0) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xC;
                (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            }
        }
    }
    return func_80033648(arg0);
}
