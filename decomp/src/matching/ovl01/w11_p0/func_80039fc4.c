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
    u8 pad0[2];
    u8 f02;
    u8 pad3[5];
} Sub8;

typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u16 f04;
    u8 pad06[5];
    u8 f0B;
    u8 pad0C[6];
    u16 f12;
    u16 f14;
    u8 pad16[10];
    u8 f20;
    u8 f21;
    u8 pad22[10];
    u16 f2C;
    u16 f2E;
    u16 f30;
    u8 pad32[0x12];
    s16 f44;
    s16 f46;
    u8 pad48[0x28];
    Sub8 *f70;
} Struct7C;

extern u32 func_80033604(void);
extern void func_80039ba8(void);
extern Struct7C *D_800ebb94;

void func_80039fc4(void) {
    func_80039ba8();
    D_800ebb94->f04 += (u8)((u8)func_80033604() % 5U) << 9;
    D_800ebb94->f21 += func_80033604() & 1;
    {
        u8 *q = (u8 *)D_800ebb94->f70;
        q += D_800ebb94->f21 * 8;
        D_800ebb94->f20 = q[2];
    }
    D_800ebb94->f2C += (s8)D_800ebb94->f02;
    D_800ebb94->f2E += (s8)D_800ebb94->f03;
    D_800ebb94->f30 += (s8)D_800ebb94->f0B;
    D_800ebb94->f44 = D_800ebb94->f12 + (u8)((u8)func_80033604() % 5U) * 3;
    D_800ebb94->f46 = D_800ebb94->f14 + (u8)((u8)func_80033604() % 5U) * 3;
}
