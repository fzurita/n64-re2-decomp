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
    u8 pad[0x18268];
    s32 unk18268;
} S_800c76b0;

extern void func_80077adc(s32, s32);
extern S_800c76b0 D_800c76b0;
extern u8 D_8012bf99;
void func_80092608(void) {
    if ((D_800c76b0.unk18268 & 0x6000) != 0) {
        func_80077adc(0x04050000, 0);
        D_8012bf99 = 0;
    }
}
