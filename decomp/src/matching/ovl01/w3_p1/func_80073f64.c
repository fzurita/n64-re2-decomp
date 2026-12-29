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
    u8 pad[0x19A60];
    s32 f19a60;
} S73f64;

extern s32 func_8006d628();
extern S73f64 D_800c76b0;

s32 func_80073f64(void *arg0) {
    if (!(D_800c76b0.f19a60 & 0x02000000)) {
        func_8006d628((*(u16 *)(arg0)), (*(u8 *)((s8 *)(arg0) + (3))));
    }
    return 0;
}
