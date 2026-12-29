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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Entry35;

extern s32 func_80037780();
extern s32 func_80040e58();
extern s32 func_8004276c();
extern s32 D_800e9028;
extern Entry35 ovl35_D_80166858[];
void ovl35_801664b0(void *arg0, s32 arg1, SVECTOR *arg2, s32 arg3) {
    SVECTOR sv;
    MATRIX mat;
    Entry35 *temp_s0;

    temp_s0 = &ovl35_D_80166858[arg1 & 0x7F];
    func_80040e58((unsigned char *)(arg0) + 0x64, &mat);
    func_8004276c(&mat, arg3, &sv);
    sv.vx += arg2->vx;
    sv.vy += arg2->vy;
    sv.vz += arg2->vz;
    func_80037780(((temp_s0->b0 & 0x7F) << 0x18) | ((temp_s0->b1 + temp_s0->h2) << 0x10) | temp_s0->h4, (*(s16 *)((s8 *)(arg0) + (0x66))), &D_800e9028, &sv);
}
