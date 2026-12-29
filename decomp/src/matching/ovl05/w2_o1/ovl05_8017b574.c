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

extern s32 func_800274f8();
extern s32 func_8002767c();
extern s32 func_8006c070();
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c9;
s32 ovl05_8017b574(void) {
    s32 var_v0;
    s32 pad[2];

    var_v0 = func_8002767c(0);
    if (var_v0 != 0) {
        func_800274f8(0x200, 0, 7, 1);
        ovl05_D_8017e5bf &= 0xF7;
        ovl05_D_8017e5c9 = 1;
        var_v0 = func_8006c070(1);
    }
    return var_v0;
}
