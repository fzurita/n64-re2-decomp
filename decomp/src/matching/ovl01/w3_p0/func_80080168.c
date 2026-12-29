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

typedef struct {
    u8 pad[0x19AE6];
    s16 f19AE6;
} S_800c76b0;

extern s32 func_80032ef4();
extern s32 func_80032f64();
extern S_800c76b0 D_800c76b0;

void func_80080168(void *arg0) {
    if (func_80032f64(arg0, D_800c76b0.f19AE6, 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    } else {
        func_80032ef4(arg0, D_800c76b0.f19AE6, 0xA0);
    }
}
