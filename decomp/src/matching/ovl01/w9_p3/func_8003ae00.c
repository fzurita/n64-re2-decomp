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
    u8 pad0[0x19C2A];
    u16 f_19c2a;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[4];
} S_70;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[9];
    u8 fB;
    u8 padC[0xC];
    u16 f18;
    u8 pad1A;
    u8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    u8 pad22[8];
    u16 f2A;
    u8 pad2C[0x44];
    S_70 *f70;
} S_ebb94;

extern u8 func_80033604(void);
extern void func_8003aa3c(void);
extern S_800c76b0 D_800c76b0;
extern S_ebb94 *D_800ebb94;

void func_8003ae00(void) {
    s32 pad[6];

    D_800ebb94->f1B = (u8)D_800c76b0.f_19c2a - 9;
    D_800ebb94->f0 = 0x16;
    D_800ebb94->f1 = 0xF;
    D_800ebb94->f18 = 0xB403;
    D_800ebb94->f2A |= 0x20;
    D_800ebb94->f21 = 0x12;
    D_800ebb94->f20 = ((S_70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    if ((D_800c76b0.f_19c2a & 0x1F) == 9) {
        D_800ebb94->fB = (func_80033604() % 3U) + 10;
    } else {
        S_ebb94 *p0 = D_800ebb94;
        p0->fB = 0xF;
        if (((u32)p0 << 1) & 1U) {
            D_800ebb94->fB = (u8)D_800c76b0.f_19c2a;
        }
    }
    func_8003aa3c();
}
