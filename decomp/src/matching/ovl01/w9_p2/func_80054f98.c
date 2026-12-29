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

extern void func_80027148(s32);
extern void func_800479c8(void *, void *, s32, s32);
extern void func_8004cd88(s32);
extern s32 func_80053844(s32, s32, s32, s32);
extern void func_80053d38(void);
extern void func_80053eb8(s32);
extern void func_80054084(void *, void *);
extern void func_80077adc(s32, s32);

typedef struct {
    u8 pad0[0xE];
    u8 fE;
} S_800e9174;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[0x2D1];
    u8 f2D5;
    u8 pad2D6[2];
    u8 f2D8;
    u8 pad2D9;
    u8 f2DA;
    u8 f2DB;
    u8 f2DC;
    u8 f2DD;
    u8 pad2DE[0x22];
    u8 f300[0x16C][0x10];
} S_10d940;

typedef struct {
    u8 pad0[0x20F5B];
    u8 f20F5B;
    u8 pad20F5C[0x6A1];
    u8 f215FD;
} S_800c76b0;

typedef struct {
    u16 d[8];
} Entry16;

extern u8 *D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern S_800e9174 D_800e9174;
extern Entry16 D_8010c280[0x16C];
extern S_10d940 *D_8010d940;
extern s32 D_8010d944;

void func_80054f98(s32 arg0, s32 arg1) {
    S_10d940 *p;
    u32 i;

    D_800e9174.fE = 0;
    p = D_8010d940;
    func_800479c8(D_800c52dc + 0x3B800, &D_8010d944, 0x14D4, 1);
    D_800e9174.fE = 0;
    func_80053d38();
    for (i = 0; i < 0x16C; i++) {
        func_80054084(p->f300[i], &D_8010c280[i]);
    }
    p->f2DA = 0x40;
    p->f2DB = 4;
    p->f3 = 0;
    p->f2 = 0;
    p->f2D5 = 0;
    p->f2D8 = 0;
    p->f2DC = 0;
    p->f2DD = D_800c76b0.f215FD;
    func_80027148(arg0);
    func_8004cd88(1);
    if (arg1 != 0) {
        func_80077adc(0x02060000, 0);
        D_800c76b0.f20F5B = 0;
        while (func_80053844(0xC, 0xA, 0xFC, 0x8B) != 0) {
            func_80053eb8(0x16C);
            func_8004cd88(1);
        }
    }
}
