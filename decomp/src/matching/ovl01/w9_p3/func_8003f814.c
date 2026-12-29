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
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[5];
} S_70;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    s16 f6;
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[0xB];
    s8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    s16 f22;
    s16 f24;
    s16 f26;
    s16 f28;
    u8 pad2A[0xA];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0xA];
    s16 f44;
    s16 f46;
    s16 f48;
    u8 pad4A[0x26];
    S_70 *f70;
} S_ebb94;

extern void func_80038a20(s32, s32, void *, void *);
extern void func_80077adc(s32, VECTOR *);
extern s32 D_800e9028;
extern S_ebb94 *D_800ebb94;

void func_8003f814(void) {
    VECTOR v1;
    VECTOR v2;

    D_800ebb94->f4 = 0x1000;
    D_800ebb94->f6 = 0x1000;
    D_800ebb94->f21 = 10;
    D_800ebb94->f20 = ((S_70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    D_800ebb94->fC = D_800ebb94->f8 = 0;
    D_800ebb94->fE = D_800ebb94->f9 = 0;
    D_800ebb94->f1 = 0;
    switch (D_800ebb94->f1B & 0x7F) {
    case 0:
        D_800ebb94->f1B = 3;
        D_800ebb94->f48 = 0;
        if (!(D_800ebb94->f1B & 0x80)) {
            v1.vx = D_800ebb94->f34;
            v1.vy = D_800ebb94->f36;
            v1.vz = D_800ebb94->f38;
            v2.vx = D_800ebb94->f24;
            v2.vy = D_800ebb94->f26;
            v2.vz = D_800ebb94->f28;
            func_80077adc(0x031D0001, &v1);
            func_80038a20(0x04091800, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        }
        break;
    case 1:
        D_800ebb94->f1B = 3;
        D_800ebb94->f44 = 0x400;
        D_800ebb94->f46 = 0x800;
        D_800ebb94->f48 = 0;
        break;
    case 2:
        D_800ebb94->f1B = 3;
        D_800ebb94->f44 = 0xC00;
        D_800ebb94->f46 = 0x800;
        D_800ebb94->f48 = 0;
        break;
    }
}
