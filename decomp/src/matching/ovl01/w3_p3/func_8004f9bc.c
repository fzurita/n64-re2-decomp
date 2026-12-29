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
    u8 data[8];
} S8;

typedef struct {
    u8 pad0[16];
    S8 s;
    u8 pad1[16];
} Frame;

extern S8 D_800b8ba0;
void func_8004f9bc(void) {
    Frame f;
    f.s = D_800b8ba0;
}
