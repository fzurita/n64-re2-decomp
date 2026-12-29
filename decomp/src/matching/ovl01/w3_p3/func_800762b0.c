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
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x215F8 - 0x19A60];
    s16 unk215F8;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern s32 *D_80119e20[];
extern volatile s32 D_80119e28;
extern s32 D_8011a718;
void func_800762b0(void) {
    D_80119e28 = 0;
    D_80119e28 = 1;
    D_8011a718 = D_80119e20[(D_800c76b0.unk19A5C & 0x80000000) != 0][D_800c76b0.unk215F8 + 1];
}
