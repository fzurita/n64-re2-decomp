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
    u8 pad[0x214AC];
    u16 arr[0x8E];
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

void func_800765a4(u16 *arg0) {
    s32 i = 0x8E;

    do {
        i--;
        D_800c76b0.arr[i] = arg0[i];
    } while (i != 0);
}
