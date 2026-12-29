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
extern s32 ovl12_80165b38();
extern s32 ovl12_80166980();
void ovl12_801660e0(void *arg0) {
    s32 var_v1;
    u32 var_s0;
    s32 col;

    ovl12_80165b38();
    if (((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) || ((*(u8 *)((s8 *)(arg0) + (5))) == 0x10)) {
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 6;
        var_s0 = 0;
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 7);
        } while (var_s0 < 6U);
        var_s0 = 0;
        col = 0x202020;
        var_v1 = 0;
        do {
            var_s0 += 1;
            (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
            var_v1 += 0x178;
        } while (var_s0 < 0x11U);
    }
}
