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

#define MAXJSAMPLE 255
#define SCALEBITS 16
#define ONE_HALF ((s32)1 << (SCALEBITS - 1))
#define FIX(x) ((s32)((x) * (1L << SCALEBITS) + 0.5))

typedef struct {
    u8 pad0[0x10];
    s32 *Cr_r_tab;
    s32 *Cb_b_tab;
    s32 *Cr_g_tab;
    s32 *Cb_g_tab;
    s32 pad20;
    s32 spare_full;
    s32 out_row_width;
    u32 rows_to_go;
} my_upsampler;

typedef struct {
    u8 pad0[0x60];
    u32 output_height;
    u8 pad64[0x11C];
    my_upsampler *upsample;
} jpeg_decompress_struct;

extern s32 D_800e9260;
extern s32 D_800e9264[256];
extern s32 D_800e9664[256];
extern s32 D_800e9a64[256];
extern s32 D_800e9e64[256];

void func_8002de10(jpeg_decompress_struct *cinfo) {
    my_upsampler *upsample = cinfo->upsample;
    s32 i, x2;

    upsample->spare_full = 0;
    upsample->rows_to_go = cinfo->output_height;
    upsample->Cr_r_tab = D_800e9264;
    upsample->Cb_b_tab = D_800e9664;
    upsample->Cr_g_tab = D_800e9a64;
    upsample->Cb_g_tab = D_800e9e64;
    if (D_800e9260 == 0) {
        for (i = 0; i <= MAXJSAMPLE; i++) {
            x2 = 2 * i - MAXJSAMPLE;
            upsample->Cr_r_tab[i] = (FIX(1.40200 / 2) * x2 + ONE_HALF) >> SCALEBITS;
            upsample->Cb_b_tab[i] = (FIX(1.77200 / 2) * x2 + ONE_HALF) >> SCALEBITS;
            upsample->Cr_g_tab[i] = (-FIX(0.71414 / 2)) * x2;
            upsample->Cb_g_tab[i] = (-FIX(0.34414 / 2)) * x2 + ONE_HALF;
        }
        D_800e9260 = 1;
    }
}
