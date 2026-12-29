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
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0;

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x1A4];
    u16 f1AA;
    u8 pad1AC[0x10F];
    u8 f2BB;
    u8 f2BC;
    s8 f2BD;
    u8 pad2BE[8];
    u16 f2C6;
} Work;

typedef void (*Fn1)(Work *);
typedef void (*Fn3)(Work *, s32, s32);

extern u32 func_80033604(void);
extern void func_800653d0(void *, void *, u32, s32);
extern u8 func_80065628(void);
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1158;
extern Fn1 ovl13_D_80166590[];
extern Fn3 ovl13_D_801665cc[];
extern Fn1 ovl13_D_80166608[];
extern Fn3 ovl13_D_80166644[];

void ovl13_80162098(Work *arg0, s32 arg1, s32 arg2) {
    s32 flag = 0;

    if (arg0->f2BC == 0) {
        if ((func_80033604() & 0x1F) == 0) {
            arg0->f2BC = func_80033604() & 0x7F;
            arg0->f2BB = func_80065628();
        }
    }
    if (D_800c76b0.f19C72 < 0) {
        if (arg0->f2BD != 0) {
            if (arg0->f2BC != 0) {
                flag = 1;
            }
            arg0->f2BD--;
        }
    } else if (!(arg0->f2C6 & 0x40) && arg0->f2BC != 0) {
        flag = 1;
    }
    if (flag != 0) {
        func_800653d0(arg0, &D_800e1158, arg0->f2BB, 1);
        if (--arg0->f2BC == 0xFF) {
            arg0->f2BB = 0;
        }
    } else {
        func_800653d0(arg0, &D_800e1158, 0, 0);
    }
    if (arg0->f1AA & 0x80) {
        ovl13_D_80166608[arg0->f5](arg0);
        ovl13_D_80166644[arg0->f5](arg0, arg1, arg2);
    } else {
        ovl13_D_80166590[arg0->f5](arg0);
        ovl13_D_801665cc[arg0->f5](arg0, arg1, arg2);
    }
}
