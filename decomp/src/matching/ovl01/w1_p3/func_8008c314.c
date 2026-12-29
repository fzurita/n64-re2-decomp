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
    u8 pad[0x21818];
    struct {
        s8 a;
        s8 b;
        s8 c;
        s8 d;
    } arr[16];
} S_8008c314;

extern S_8008c314 D_800c76b0;

void func_8008c314(s32 arg0, s8 arg1, s8 arg2, s8 arg3) {
    D_800c76b0.arr[arg0].a = arg1;
    D_800c76b0.arr[arg0].b = arg2;
    D_800c76b0.arr[arg0].c = arg3;
}
