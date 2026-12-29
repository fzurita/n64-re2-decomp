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
    u8 pad[0x1C];
    s32 intra[64];
    s32 non_intra[64];
    s32 chroma_intra[64];
    s32 chroma_non_intra[64];
} LayerData;

extern s32 ovl02_8017bec8(s32);
extern u8 ovl02_D_801854a0[];
extern LayerData *ovl02_D_80186c94;

void ovl02_8017d880(void) {
    s32 i;

    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_intra[ovl02_D_801854a0[i]] =
                ovl02_D_80186c94->intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_non_intra[ovl02_D_801854a0[i]] =
                ovl02_D_80186c94->non_intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_non_intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
}
