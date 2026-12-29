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

typedef struct GlobalStruct_D_8013a430 { u8 pad_0[0x244]; u16 f_0x244; u8 pad_1[0x42]; s32 f_0x288; s32 f_0x28C; s32 f_0x290; s32 f_0x294; u8 pad_2[0xC]; u16 f_0x2A4; u16 f_0x2A6; s32 f_0x2A8; s32 f_0x2AC; } GlobalStruct_D_8013a430;

extern f32 func_8009bb70();
extern s32 D_800e9028;
extern s32 D_80132118;
extern GlobalStruct_D_8013a430 *D_8013a430;
s32 func_8009bd84(s32 arg0) {
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_v1_2;
    u16 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a0 = (&D_80132118)[(*(u8 *)((s8 *)(temp_a1) + (1)))];
    (*(u8 *)((s8 *)(temp_a0) + (8))) = (u8) (*(u8 *)((s8 *)(temp_a1) + (2)));
    (*(s16 *)((s8 *)(temp_a0) + (0x1AA))) = (s16) (*(u8 *)((s8 *)(temp_a1) + (3)));
    (*(s32 *)(temp_a0)) = (s32) (*(u8 *)((s8 *)(temp_a1) + (4)));
    (*(u16 *)((s8 *)(temp_a0) + (0x1E2))) = (u16) (*(u8 *)((s8 *)(temp_a1) + (5)));
    temp_v1 = (*(u16 *)((s8 *)(temp_a1) + (6)));
    (*(u16 *)((s8 *)(temp_a0) + (0x1E0))) = temp_v1;
    (*(s32 *)((s8 *)(temp_a0) + (0x10))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (8)));
    (*(s32 *)((s8 *)(temp_a0) + (0x28))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (0xA)));
    (*(s32 *)((s8 *)(temp_a0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (0xC)));
    (*(s32 *)((s8 *)(temp_a0) + (0x30))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (0xE)));
    (*(u16 *)((s8 *)(temp_a0) + (0x64))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (0x10)));
    (*(u16 *)((s8 *)(temp_a0) + (0x66))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (0x12)));
    temp_v1_2 = temp_v1;
    (*(u16 *)((s8 *)(temp_a0) + (0x68))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (0x14)));
    if (temp_v1_2 & 0x10) {
        var_v0 = (&D_80132118)[temp_v1_2 & 0xF] + 0x44;
    } else {
        var_v0 = &D_800e9028;
    }
    (*(s32 **)((s8 *)(temp_a0) + (0x70))) = var_v0;
    if (temp_v1_2 & 0x800) {
        D_8013a430->f_0x244 = 1;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_a1) + 0x16);
    func_8009bb70(temp_a0, (s32) (*(u16 *)((s8 *)(temp_a0) + (0x1E2))));
    return 1;
}
