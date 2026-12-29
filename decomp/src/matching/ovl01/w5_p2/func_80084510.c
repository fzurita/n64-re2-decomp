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
    u8 pad0[0x19A3C];
    u32 f19a3c;
    u8 pad1[0x40];
    u32 f19a80;
} S84510;

extern S84510 D_800c76b0;
extern void func_8008457c(void);

void func_80084510(void) {
    s32 pad[2];
    (void)pad;
    if (!(D_800c76b0.f19a80 & 0x80000) || (D_800c76b0.f19a3c & 0x04000100) != 0x04000000) {
        func_8008457c();
    }
}
