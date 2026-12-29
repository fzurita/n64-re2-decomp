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
    u8 pad0[0x19A78];
    u16 unk19A78;
    u8 pad1[0x275];
    u8 unk19CEF;
} S_800c76b0;

typedef struct M2cAutoStruct_ovl25_80162630_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0x1A2]; u16 f_0x1AA; u8 pad_2[0x3D]; u8 f_0x1E9; u8 pad_3[0x4A]; s32 f_0x234; } M2cAutoStruct_ovl25_80162630_arg0;
typedef struct M2cAutoElem_ovl25_80162630_ovl25_D_80163020 { u8 pad_0[0x2]; u8 f_0x2; u8 pad_end[0x4]; } M2cAutoElem_ovl25_80162630_ovl25_D_80163020;

extern s16 func_80033024();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1158;
extern M2cAutoElem_ovl25_80162630_ovl25_D_80163020 ovl25_D_80163020[];
void ovl25_80162630(M2cAutoStruct_ovl25_80162630_arg0 *arg0) {
    s32 pad[2];

    if ((func_80033024(&D_800e1158, arg0->f_0x234 + (ovl25_D_80163020[arg0->f_0x1AA & 1].f_0x2 * 0x178) + 0x4C, 0x258) != 0) && ((u8) arg0->f_0x1E9 >= 5U) && (D_800c76b0.unk19A78 == 0)) {
        if (!(D_800c76b0.unk19CEF & 0x80)) {
            arg0->f_0x4 = 0x01040000;
            D_800c76b0.unk19CEF |= 0x80;
            return;
        }
        arg0->f_0x4 = 0x01060000;
    }
}
