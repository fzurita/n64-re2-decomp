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

extern s32 func_800274e4();
extern s32 func_80027874();
extern s32 func_8004cd08();
extern s32 func_8004cd88();
void ovl07_8016eb74(void) {
    s32 var_s0;

    var_s0 = 60;
    do {
        var_s0 -= 1;
        func_800274e4(2, 1);
        func_8004cd88(1);
    } while (var_s0 != 0);
    func_80027874();
    func_800274e4(2, 1);
    func_8004cd08(1);
}
