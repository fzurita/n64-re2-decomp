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
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec8;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec6;

typedef struct {
    u32 f0;
    u8 pad4[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x240];
    u8 f2B4;
    u8 pad2B5[0x1B];
    s16 f2D0;
    s16 f2D2;
    s16 f2D4;
} Work;

extern s32 func_8006a7ec(s32);
extern void func_8008383c(s32, s32, SVec8 *, SVec8 *);
extern SVec8 ovl14_D_801686c8;
extern SVec6 ovl14_D_801689c0[][4];
extern SVec6 ovl14_D_80168d58;

void ovl14_801620a4(Work *arg0) {
    SVec8 vec = ovl14_D_801686c8;
    s32 idx;

    func_8008383c(arg0->f66, arg0->f70, &vec, &vec);
    arg0->f28 = arg0->f2D0 + vec.x;
    arg0->f2C += vec.y;
    arg0->f30 = arg0->f2D4 + vec.z;
    idx = func_8006a7ec(arg0->f70);
    ovl14_D_80168d58.x = ovl14_D_801689c0[idx][arg0->f2B4].x;
    ovl14_D_80168d58.y = ovl14_D_801689c0[idx][arg0->f2B4].y;
    ovl14_D_80168d58.z = ovl14_D_801689c0[idx][arg0->f2B4].z;
    arg0->f0 &= ~8;
}
