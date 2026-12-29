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
    s16 x, y, z, pad;
} SVECTOR;

typedef struct {
    s32 x, y, z;
} VECTOR;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x12E];
    u8 f1A2;
    u8 pad1A3[0x129];
    u8 f2CC;
} Work;

typedef struct {
    u8 pad00[0x199B8];
    s32 f199B8;
} GState;

extern void func_800667d4(VECTOR *, s32, s32, s32);
extern u16 func_8006a42c(s32 *, s32);
extern void func_8008383c(s16, s32, SVECTOR *, SVECTOR *);
extern GState D_800c76b0;
extern SVECTOR ovl14_D_80168758;

s32 ovl14_80162f58(Work *arg0, s16 arg1, s32 arg2) {
    SVECTOR sv = ovl14_D_80168758;
    VECTOR pos;
    s32 diff;
    s32 abs_diff;

    func_8008383c(arg0->f66, arg0->f70, &sv, &sv);
    pos.x = arg0->f28 + sv.x;
    pos.z = arg0->f30 + sv.z;
    func_800667d4(&pos, 0x190, 1 << arg0->f1A2, 0x400);
    if (D_800c76b0.f199B8 != 0) {
        if (arg0->f2CC == 0) {
            s32 ang = ((func_8006a42c(&arg0->f28, D_800c76b0.f199B8) << 10) + 0x800) & 0xFFF;
            diff = (arg0->f66 & 0xFFF) - ang;
            abs_diff = diff < 0 ? -diff : diff;
            if (abs_diff > 0x800) {
                diff -= 0x1000;
            }
            if (diff != 0) {
                arg0->f2CC = arg1;
            } else {
                arg0->f2CC = -arg1;
            }
            if (arg2 != 0) {
                arg0->f2CC = -(s32)arg0->f2CC;
            }
        }
        arg0->f66 += (s8)arg0->f2CC;
        return 1;
    }
    arg0->f2CC = 0;
    return 0;
}
