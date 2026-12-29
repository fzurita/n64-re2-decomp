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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[0x15];
    s16 f18;
    u8 pad1A[8];
    u16 f22;
    u8 pad24[8];
    u8 f2C[0xE];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
} S_800ebb94;

extern u8 func_80033604(void);
extern void func_80038a20(s32, s16, s32, void *);
extern S_800ebb94 *D_800ebb94;

void func_80040584(void) {
    S_800ebb94 *p;
    switch (D_800ebb94->f2) {
    case 0:
        func_80038a20(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 1:
    case 3:
        func_80038a20(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        func_80038a20(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 2:
    case 4:
    case 5:
        break;
    case 6:
        func_80038a20(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        p = D_800ebb94;
        p->f1 = 0;
        p->f0 = 0;
        p->f18 = 0;
        break;
    }
    D_800ebb94->f2++;
}
