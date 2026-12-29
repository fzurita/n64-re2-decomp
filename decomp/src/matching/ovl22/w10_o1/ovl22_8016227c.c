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
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x22];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2C];
    s16 f66;
    u8 pad68[0x1BC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
} Work;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;

typedef struct {
    u8 pad0[0x4E];
    s16 f4E;
    u8 pad50[6];
    s16 f56;
    u8 pad58[0x120];
} Part;

extern s16 func_80032d14(s32, s32, s32, s32);
extern void func_80032ef4(void *, s16, s32);
extern Work D_800e1130;

void ovl22_8016227c(Work *arg0, SVec *arg1, s32 arg2) {
    Work *pl = &D_800e1130;
    s32 x = arg1->x;
    s32 z = arg1->z;
    Part *part;

    pl->f4 = 0x05000000;
    part = (Part *)(arg0->f234 + arg2 * 0x178);
    if (((func_80032d14(x, z, pl->f34, pl->f38) - pl->f66 + 0x400) & 0xFFF) < 0x800) {
        func_80032ef4(pl, arg0->f66, 0x200);
        arg1->x = pl->f2A + (part->f4E - arg1->x);
        arg1->z = pl->f32 + (part->f56 - arg1->z);
        *((u8 *)pl + 5) += 1;
    } else {
        func_80032ef4(pl, arg0->f66 - 0x800, 0x200);
        arg1->x = pl->f2A - (part->f4E - arg1->x);
        arg1->z = pl->f32 - (part->f56 - arg1->z);
    }
    pl->f250 = arg0;
    pl->f224 = arg0->f224;
    pl->f228 = arg0->f228;
}
