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

extern void func_8002fc94();
extern void func_8002fcec();
extern s32 func_80030b8c();
void func_80030d0c(void *arg0) {
    s32 var_s0;

    var_s0 = 1;
    do {
        func_80030b8c(arg0, var_s0);
        var_s0 -= 1;
    } while (var_s0 >= 0);
    func_8002fc94(arg0, (*(s32 *)((s8 *)(arg0) + (4))), 0x50);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    func_8002fcec(arg0);
}
