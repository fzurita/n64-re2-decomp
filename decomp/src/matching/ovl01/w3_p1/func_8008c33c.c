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
    u8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
} S8c33cItem;

typedef struct {
    u8 pad[0x21818];
    S8c33cItem arr[32];
} S8c33c;

extern S8c33c D_800c76b0;

void func_8008c33c(s32 arg0, s8 arg1) {
    if (D_800c76b0.arr[arg0].f2 == 1) {
        D_800c76b0.arr[arg0 + 1].f1 = arg1;
    }
    if (D_800c76b0.arr[arg0].f2 == 2) {
        D_800c76b0.arr[arg0 - 1].f1 = arg1;
    }
    D_800c76b0.arr[arg0].f1 = arg1;
}
