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
    u8 pad0[0x1C];
    s32 intra_quantizer_matrix[64];
    s32 non_intra_quantizer_matrix[64];
    s32 chroma_intra_quantizer_matrix[64];
    s32 chroma_non_intra_quantizer_matrix[64];
} LayerData;

extern void ovl02_8017bbe8(s32);
extern s32 ovl02_8017bec8(s32);
extern void ovl02_8017d61c(void);
extern s32 ovl02_D_80185744;
extern s32 ovl02_D_80185748;
extern LayerData *ovl02_D_80186c94;
extern u8 ovl02_D_801854a0[];
extern u8 ovl02_D_80185520[];

void ovl02_8017d25c(void) {
    s32 i;

    ovl02_D_80185744 = ovl02_8017bec8(12);
    ovl02_D_80185748 = ovl02_8017bec8(12);
    ovl02_8017bec8(4);
    ovl02_8017bec8(4);
    ovl02_8017bec8(18);
    ovl02_8017bbe8(1);
    ovl02_8017bec8(10);
    ovl02_8017bec8(1);
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->intra_quantizer_matrix[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->intra_quantizer_matrix[i] = ovl02_D_80185520[i];
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->non_intra_quantizer_matrix[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->non_intra_quantizer_matrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        ovl02_D_80186c94->chroma_intra_quantizer_matrix[i] = ovl02_D_80186c94->intra_quantizer_matrix[i];
        ovl02_D_80186c94->chroma_non_intra_quantizer_matrix[i] = ovl02_D_80186c94->non_intra_quantizer_matrix[i];
    }
    ovl02_8017d61c();
}
