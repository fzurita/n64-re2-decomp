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
    u8 pad0[0x1825C];
    u16 f1825c;
    u8 pad1[0xA];
    s32 f18268;
} G800c76b0;

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0xA];
    u8 f0c;
} S8012bf98;

extern void func_80077adc(s32, s32);
extern G800c76b0 D_800c76b0;
extern S8012bf98 D_8012bf98;

void func_80092994(void) {
    if (D_800c76b0.f1825c & 0x4000) {
        D_8012bf98.f0c = 1;
        D_8012bf98.f01++;
        func_80077adc(0x04040000, 0);
        return;
    }
    if (D_800c76b0.f18268 & 0x3000) {
        func_80077adc(0x04060000, 0);
        D_8012bf98.f01 = 0;
    }
}
