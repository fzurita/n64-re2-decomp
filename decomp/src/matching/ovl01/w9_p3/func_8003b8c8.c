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
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fC;
    u8 padE[0x14];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} S_800ebb94;

typedef struct {
    u8 pad0[0x4A];
    s16 f4A;
    u8 pad4C[0x30];
} S_800ebda8;

extern u8 func_80038a20(s32, s32, void *, void *);
extern void func_80069f1c(VECTOR *, s32, s32, s32);
extern s32 D_800e9028;
extern void (*D_800eb9b0[])(void);
extern S_800ebb94 *D_800ebb94;
extern S_800ebda8 D_800ebda8[];
extern s32 D_8011270c;

void func_8003b8c8(void) {
    VECTOR vec;
    s16 v;
    u8 idx;

    v = D_800ebb94->fC;
    if (v <= 0) {
        D_800ebb94->fC = D_800ebb94->f8 = 0;
    } else if (v >= 0x3D) {
        if ((u8)(D_800ebb94->f2 % 15U) == 0) {
            idx = func_80038a20((((s32)(D_800ebb94->f3A * 4)) / 5) | 0x05040000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
            if (idx < 0xFF) {
                D_800ebda8[idx].f4A = 1;
            }
        }
    }
    D_800ebb94->f2++;
    vec.vx = D_800ebb94->f34;
    vec.vy = D_800ebb94->f36 - 100;
    vec.vz = D_800ebb94->f38;
    func_80069f1c(&vec, 2, 0x2000, 0);
    if (D_8011270c != 0) {
        D_800eb9b0[D_800ebb94->f3]();
    }
}
