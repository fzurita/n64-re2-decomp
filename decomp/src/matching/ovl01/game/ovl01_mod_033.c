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
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x14];
    s32 f24;
    u8 pad28[0x28];
} Comp2a7b4;

typedef struct {
    u8 pad0[0x3C];
    s32 **f3C;
    s32 **f40;
} Sub168;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad24[0x8C];
    Comp2a7b4 *fB0;
    u8 padB4[0x58];
    s32 f10C;
    u8 pad110[0x58];
    Sub168 *f168;
} Arg2a7b4;

void func_8002a7b4(Arg2a7b4 *arg0) {
    Sub168 *temp_s0 = arg0->f168;
    s32 temp_v1 = arg0->f10C;
    Comp2a7b4 *p = arg0->fB0;
    s32 i;

    for (i = 0; i < arg0->f20; i++, p++) {
        s32 temp_lo = (p->fC * p->f24) / arg0->f10C;
        s32 *t2 = temp_s0->f3C[i];
        s32 *t0 = temp_s0->f40[i];
        s32 j;
        for (j = 0; j < temp_lo; j++) {
            t2[j - temp_lo] = t2[temp_lo * (temp_v1 + 1) + j];
            t0[j - temp_lo] = t0[temp_lo * (temp_v1 + 1) + j];
            t2[temp_lo * (temp_v1 + 2) + j] = t2[j];
            t0[temp_lo * (temp_v1 + 2) + j] = t0[j];
        }
    }
}
