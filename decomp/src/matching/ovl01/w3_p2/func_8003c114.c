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
    u8 pad[2];
    u8 f2;
    u8 pad3[5];
} Elem70;

typedef struct {
    s32 f0;
    u8 pad4[4];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[8];
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x4E];
    Elem70 *f70;
} S_800ebb94;

extern S_800ebb94 *D_800ebb94;

void func_8003c114(void) {
    S_800ebb94 *p1;
    S_800ebb94 *p2;

    *(s32 *)D_800ebb94 = 0;
    p1 = D_800ebb94;
    p1->f9 = 0;
    p1->f8 = 0;
    p2 = D_800ebb94;
    p2->f21 = 6;
    p2->fE = 0;
    p2->fC = 0;
    D_800ebb94->f20 = ((Elem70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    D_800ebb94->f18 &= 0xA001;
}
