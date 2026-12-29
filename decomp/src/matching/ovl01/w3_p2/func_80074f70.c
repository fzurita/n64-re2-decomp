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
    u32 f19A5C;
} S_800c76b0;

extern void func_80074fbc(s32);
extern S_800c76b0 D_800c76b0;

void func_80074f70(void) {
    if (D_800c76b0.f19A5C & 8) {
        func_80074fbc(1);
    } else if (D_800c76b0.f19A5C & 4) {
        func_80074fbc(2);
    }
}
