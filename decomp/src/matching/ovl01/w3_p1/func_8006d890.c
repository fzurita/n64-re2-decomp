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
    u8 pad[0x19A5C];
    s32 f19a5c;
} S6d890;

extern s32 func_800274f8();
extern s32 func_800275c0();
extern S6d890 D_800c76b0;

void func_8006d890(void) {
    if (D_800c76b0.f19a5c & 0x80000) {
        func_800274f8(0x102, -0x8000, 2, 7);
        func_800275c0(2, 0x1800, 0, 0);
    }
}
