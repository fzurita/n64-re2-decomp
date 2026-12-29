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

typedef struct M2cAutoStruct_func_8007d4b0_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0x5E]; u16 f_0x66; u8 pad_2[0x144]; s32 f_0x1AC; u8 pad_3[0xB0]; s16 f_0x260; s16 f_0x262; u8 pad_4[0x54]; u16 f_0x2B8; u16 f_0x2BA; s16 f_0x2BC; u8 pad_5[0x2]; u16 f_0x2C0; } M2cAutoStruct_func_8007d4b0_arg0;

extern s32 func_80032dbc();
extern s32 func_80032ef4();
extern s32 func_80033604();
extern s32 func_8004e774();
void func_8007d4b0(M2cAutoStruct_func_8007d4b0_arg0 *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;

    if (arg0->f_0x1AC & 1) {
        if (!(arg0->f_0x2B8 & 0x1000)) {
            temp_v0 = arg0->f_0x2C0 + 1;
            arg0->f_0x2C0 = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 | 0x1000);
                temp_s0 = func_80033604();
                temp_s0_2 = ((((s32) (temp_s0 & 0xFF) >> (func_80033604() & 3)) & 1) << 8) - 0x880;
                arg0->f_0x2C0 = 0xFU;
                arg0->f_0x2BC = (s16) (arg0->f_0x66 - temp_s0_2);
                return;
            }
        }
        if (!(arg0->f_0x1AC & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(arg0->f_0x2B8 & 0x1000)) {
        arg0->f_0x2C0 = 0U;
block_7:
        if (arg0->f_0x2B8 & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16) arg0->f_0x2C0 != 0) {
        func_80032ef4(arg0, arg0->f_0x2BC, 0x50);
        temp_v0_2 = arg0->f_0x2C0 - 1;
        arg0->f_0x2C0 = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 & 0xEFFF);
        }
    } else {
block_11:
        if ((u16) arg0->f_0x2BA < 0xBB8U) {
            arg0->f_0x4 = 0x01010000;
            return;
        }
        func_80032dbc(arg0, arg0->f_0x260, arg0->f_0x262, 0x38);
        func_8004e774(arg0);
    }
}
