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

extern s32 ovl02_8017bec8();
extern s32 ovl02_8017f6bc();
extern s32 ovl02_8017f7a0();
extern void ovl02_801803e4();

void ovl02_801802a8(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector) {
    s32 motion_code;
    s32 motion_residual;

    motion_code = ovl02_8017f6bc();
    motion_residual = (h_r_size != 0 && motion_code != 0) ? ovl02_8017bec8(h_r_size) : 0;
    ovl02_801803e4(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv) {
        dmvector[0] = ovl02_8017f7a0();
    }

    motion_code = ovl02_8017f6bc();
    motion_residual = (v_r_size != 0 && motion_code != 0) ? ovl02_8017bec8(v_r_size) : 0;
    if (mvscale) {
        PMV[1] >>= 1;
    }
    ovl02_801803e4(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale) {
        PMV[1] <<= 1;
    }
    if (dmv) {
        dmvector[1] = ovl02_8017f7a0();
    }
}
