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

typedef struct M2cAutoStruct_ovl17_801666c8_arg0 {
    s32 f_0x0;
    u8 pad_0[0x1];
    u8 f_0x5;
    u8 f_0x6;
    u8 pad_1[0x25];
    s32 f_0x2C;
    u8 pad_2[0x1B8];
    s32 f_0x1E8;
    u8 pad_3[0xA];
    s16 f_0x1F6;
    u8 pad_4[0xE];
    u8 f_0x206;
    u8 pad_5[0xBA];
    s8 f_0x2C1;
    u8 pad_6[0x14];
    s8 f_0x2D6;
} M2cAutoStruct_ovl17_801666c8_arg0;

typedef struct {
    u8 pad[0x19AAC];
    s32 unk19AAC;
} S_800c76b0;

extern s32 func_80033604();
extern s32 func_80089d54();
extern s32 ovl17_801668b4();
extern S_800c76b0 D_800c76b0;
void ovl17_801666c8(M2cAutoStruct_ovl17_801666c8_arg0 *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    if (arg0->f_0x5 == 0) {
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f_0x5 = 1U;
            arg0->f_0x206 = (u8) ((func_80033604() & 0x1F) + 0x1E);
        }
    } else {
        temp_v0 = arg0->f_0x206 - 1;
        arg0->f_0x206 = temp_v0;
        if ((temp_v0 << 0x18) == 0) {
            arg0->f_0x1E8 = 0x0D000700;
            arg0->f_0x5 = 0U;
        }
    }
    if (arg0->f_0x6 == 0) {
        arg0->f_0x6 = 1U;
        arg0->f_0x2C1 = 2;
        arg0->f_0x1F6 = 0;
    }
    if (arg0->f_0x2D6 < 0) {
        ovl17_801668b4(arg0);
    }
    arg0->f_0x0 |= 0x04000000;
    if (arg0->f_0x2C < D_800c76b0.unk19AAC) {
        arg0->f_0x0 |= 0x08000000;
    }
}
