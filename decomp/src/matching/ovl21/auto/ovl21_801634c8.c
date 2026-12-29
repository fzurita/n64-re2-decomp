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

extern s32 func_80032d14();
extern s32 func_800408c0();
extern s32 func_80040968();
extern s32 func_80040e58();
void ovl21_801634c8(void *arg0) {
    s16 temp_v0;
    s32 var_v0;

    temp_v0 = func_80032d14(-0x6270, -0x708, (*(s16 *)((s8 *)(arg0) + (0x32))), (*(s16 *)((s8 *)(arg0) + (0x2E))));
    (*(s16 *)((s8 *)(arg0) + (0x2B4))) = temp_v0;
    (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) (((s32) (func_800408c0(temp_v0) * 0x708) / 4096) - 0x6270);
    var_v0 = -(func_80040968((*(s16 *)((s8 *)(arg0) + (0x2B4)))) * 0x708);
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((var_v0 >> 0xC) - 0x708);
    (*(s16 *)((s8 *)(arg0) + (0x1DA))) = 0xC00;
    (*(s16 *)((s8 *)(arg0) + (0x1DC))) = (s16) (0xC00 - (u16) (*(s16 *)((s8 *)(arg0) + (0x2B4))));
    func_80040e58((unsigned char *)(arg0) + 0x1D8, (*(s32 *)((s8 *)(arg0) + (0x70))));
}
