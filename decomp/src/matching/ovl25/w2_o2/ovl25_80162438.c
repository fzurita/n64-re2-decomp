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

typedef struct M2cAutoStruct_ovl25_80162438_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0x1A2]; u16 f_0x1AA; u8 pad_2[0x88]; s32 f_0x234; } M2cAutoStruct_ovl25_80162438_arg0;
typedef struct M2cAutoElem_ovl25_80162438_ovl25_D_80163020 { u8 pad_0[0x2]; u8 f_0x2; u8 pad_end[0x4]; } M2cAutoElem_ovl25_80162438_ovl25_D_80163020;

extern s32 func_80033024();
extern s32 D_800e1158;
extern u8 ovl25_D_80163020;
void ovl25_80162438(M2cAutoStruct_ovl25_80162438_arg0 *arg0) {
    u8 pad[4];
    if ((func_80033024(&D_800e1158, arg0->f_0x234 + (((M2cAutoElem_ovl25_80162438_ovl25_D_80163020 *)&ovl25_D_80163020)[arg0->f_0x1AA & 1].f_0x2 * 0x178) + 0x4C, 0x384) << 0x10) != 0) {
        arg0->f_0x4 = 0x01030000;
    }
}
