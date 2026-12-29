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

typedef struct M2cAutoStruct_ovl35_80165898_arg0 {
    s32 f_0x0;
    u8 pad_0[0x1];
    u8 f_0x5;
} M2cAutoStruct_ovl35_80165898_arg0;

typedef struct {
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0;

extern s32 ovl35_801658f4();
extern S_800c76b0 D_800c76b0;
void ovl35_80165898(M2cAutoStruct_ovl35_80165898_arg0 *arg0) {
    if (arg0->f_0x5 == 0) {
        arg0->f_0x5 = 1U;
        arg0->f_0x0 |= 0x42;
        D_800c76b0.unk19A78 &= 0xFFDF;
    }
    ovl35_801658f4(arg0);
}
