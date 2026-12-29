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

typedef struct M2cAutoStruct_func_800044f0_arg0 { u8 pad_0[0x20]; s32 f_0x20; s32 f_0x24; s32 f_0x28; u8 pad_1[0x20]; s32 f_0x4C; } M2cAutoStruct_func_800044f0_arg0;

extern s32 func_800013b0();
extern s32 func_800013d4();
extern s32 D_80012820;
extern s32 D_8010b6f8;
void *func_800044f0(M2cAutoStruct_func_800044f0_arg0 *arg0) {
    arg0->f_0x20 = 0;
    arg0->f_0x24 = 0;
    arg0->f_0x28 = 0;
    if (D_80012820 == 0) {
        D_80012820 = D_8010b6f8;
    }
    func_800013b0(D_80012820);
    arg0->f_0x4C = func_800013d4(0x8000);
    return arg0;
}
