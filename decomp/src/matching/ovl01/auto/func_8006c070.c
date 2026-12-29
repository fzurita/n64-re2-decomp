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

extern s32 func_8000cb60();
extern s32 D_80112784;
extern s32 D_80112788;
extern s32 D_80112a24;
void func_8006c070(s32 arg0) {
    s32 temp_v0;

    D_80112784 = arg0;
    if ((arg0 == 0) && (D_80112788 != 0)) {
        do {
            func_8000cb60(&D_80112a24, 0, 0);
            temp_v0 = D_80112788 - 1;
            D_80112788 = temp_v0;
        } while (temp_v0 != 0);
    }
}
