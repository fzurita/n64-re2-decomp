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
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} TargetObj;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0xB0];
    s16 f260;
    s16 f262;
    u8 pad264[0x54];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    s16 pad2BE;
    s16 f2C0;
} WorkObj;

extern void func_80032dbc(WorkObj *, s32, s32, s32);
extern s32 func_80032e74(WorkObj *, s32, s32, s32);
extern void func_80032ef4(WorkObj *, s32, s32);
extern s32 func_80033604(void);
extern void func_8004e774(WorkObj *);
extern TargetObj *D_8011b54c;
extern u16 D_8011b560;

void func_8007d300(WorkObj *arg0) {
    TargetObj *tgt = D_8011b54c;
    u32 dist = D_8011b560;

    if ((arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0++;
        if (arg0->f2C0 >= 61) {
            s32 r1, r2, d;
            arg0->f2B8 |= 0x1000;
            r1 = func_80033604();
            r2 = func_80033604();
            d = ((((r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
            arg0->f2C0 = 15;
            arg0->f2BC = arg0->f66 - d;
            return;
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        func_80032ef4(arg0, arg0->f2BC, 80);
        if (--arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (arg0->f2BA < 3000) {
        arg0->f4 = 0x01010000;
        return;
    }
    if (dist < 2000 && func_80032e74(arg0, tgt->f28, tgt->f30, 0x400) == 0 && !(arg0->f1AC & 1)) {
        func_80032dbc(arg0, tgt->f28, tgt->f30, -56);
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, 56);
    }
    func_8004e774(arg0);
}
