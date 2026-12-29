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

extern s32 func_8003247c();
extern s32 func_800341dc();
extern f32 func_80077d18();
extern s32 ovl18_80162b9c();
extern u8 ovl18_D_80162d54[];
void ovl18_80162938(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        s32 x;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        x = (*(s32 *)((s8 *)(arg0) + (0x208)));
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) == 0) {
            func_800341dc(x, 0xBF10BF00);
        } else {
            (*(s32 *)(arg0)) |= 0x400;
        }
        func_80077d18(7, arg0);
        ovl18_80162b9c(arg0, 0, ovl18_D_80162d54[(*(u8 *)((s8 *)(arg0) + (5)))]);
        return;
    }
    func_8003247c(arg0);
}
