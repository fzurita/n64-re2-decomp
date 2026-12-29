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

typedef struct M2cAutoStruct_func_8003b14c_var_v0 { s8 f_0x0; u8 pad_0[0x17]; s16 f_0x18; } M2cAutoStruct_func_8003b14c_var_v0;
typedef struct GlobalStruct_D_800ebb94 { u8 pad_0[0x1]; u8 f_0x1; u8 f_0x2; u8 f_0x3; u16 f_0x4; u16 f_0x6; s8 f_0x8; s8 f_0x9; s8 f_0xA; u8 f_0xB; s16 f_0xC; s16 f_0xE; s16 f_0x10; u16 f_0x12; u8 pad_1[0x2]; u16 f_0x16; u16 f_0x18; u8 pad_2[0x1]; s8 f_0x1B; u8 pad_3[0x2]; u8 f_0x1E; u8 f_0x1F; u8 f_0x20; u8 f_0x21; s16 f_0x22; u8 pad_4[0x6]; u16 f_0x2A; u16 f_0x2C; u16 f_0x2E; u16 f_0x30; u8 pad_5[0x2]; s16 f_0x34; s16 f_0x36; s16 f_0x38; u16 f_0x3A; u8 pad_6[0x6]; s16 f_0x42; u8 pad_7[0x2]; u16 f_0x46; u16 f_0x48; s16 f_0x4A; u8 pad_8[0x14]; s32 f_0x60; s32 f_0x64; u8 pad_9[0x4]; s32 f_0x6C; s32 f_0x70; u8 pad_A[0x4]; s32 f_0x78; } GlobalStruct_D_800ebb94;

extern s32 func_80069f1c();
extern GlobalStruct_D_800ebb94 *D_800ebb94;
extern s32 D_8011270c;
s32 func_8003b14c(void) {
    s32 sp10[3];
    M2cAutoStruct_func_8003b14c_var_v0 *var_v0;
    sp10[0] = (s32) D_800ebb94->f_0x34;
    sp10[1] = (s32) D_800ebb94->f_0x36;
    sp10[2] = (s32) D_800ebb94->f_0x38;
    func_80069f1c((s32) sp10, 2, 0x2000, 0);
    var_v0 = D_8011270c;
    if (var_v0 != 0) {
        var_v0 = (s32) D_800ebb94;
        var_v0->f_0x0 = 0;
        var_v0->f_0x18 = 0;
    }
    return var_v0;
}
